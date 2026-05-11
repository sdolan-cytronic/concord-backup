#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image, CameraInfo
from cv_bridge import CvBridge
import cv2
import numpy as np
from inference_sdk import InferenceHTTPClient
import geometry_msgs.msg
import tf2_ros
import os
import tf2_geometry_msgs
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy
from cypick_msgs.srv import DetectedObjects
from cypick_msgs.msg import Detection
import requests
from urllib3.exceptions import InsecureRequestWarning
from ament_index_python.packages import get_package_share_directory
import yaml
requests.packages.urllib3.disable_warnings(category=InsecureRequestWarning)

# For log publishing to observer, and point cloud bundling
from cv_bridge import CvBridge
from std_msgs.msg import Header
from sensor_msgs.msg import Image, CameraInfo, PointCloud2, PointField
import sensor_msgs_py.point_cloud2 as pc2
from cypick_msgs.msg import DetectionObservation  # NEW message


class DetectionServer(Node):
    # --- NEW: minimal depth->PointCloud2 helper ---
    def _depth_to_pointcloud2(self, depth_image, camera_info, frame_id='camera_color_optical_frame', stride=4):
        if depth_image is None or camera_info is None:
            return None
        import numpy as np
        if depth_image.dtype == np.uint16:
            depth_m = depth_image.astype(np.float32) / 1000.0
        else:
            depth_m = depth_image.astype(np.float32)

        fx, fy = camera_info.k[0], camera_info.k[4]
        cx, cy = camera_info.k[2], camera_info.k[5]

        h, w = depth_m.shape
        points = []
        for v in range(0, h, stride):
            row = depth_m[v]
            for u in range(0, w, stride):
                z = row[u]
                if not np.isfinite(z) or z <= 0.0:
                    continue
                x = (u - cx) * z / fx
                y = (v - cy) * z / fy
                points.append((x, y, z))

        header = Header()
        header.stamp = self.get_clock().now().to_msg()
        header.frame_id = frame_id
        fields = [
            PointField(name='x', offset=0,  datatype=PointField.FLOAT32, count=1),
            PointField(name='y', offset=4,  datatype=PointField.FLOAT32, count=1),
            PointField(name='z', offset=8,  datatype=PointField.FLOAT32, count=1),
        ]
        return pc2.create_cloud(header, fields, points)

    def __init__(self):
        super().__init__('detection_server')
        from cypick.version import log_version_banner
        log_version_banner(self)

        # Load parameters from unified system config (fall back to old file)
        sys_config_path = get_package_share_directory('cypick') + '/config/system_config.yaml'
        old_config_path = get_package_share_directory('cypick') + '/config/detection_server_config.yaml'
        try:
            with open(sys_config_path, 'r') as file:
                config_params = yaml.safe_load(file).get('detection_server', {})
        except Exception:
            self.get_logger().warn('system_config.yaml not found, falling back to detection_server_config.yaml')
            with open(old_config_path, 'r') as file:
                config_params = yaml.safe_load(file)['/**']['ros__parameters']['detection_server']

        # Also load network section for api_url fallback
        try:
            with open(sys_config_path, 'r') as file:
                net_cfg = yaml.safe_load(file).get('network', {})
            if 'api_url' not in config_params:
                config_params['api_url'] = net_cfg.get('detection_api_url', 'http://10.64.17.233:9001')
        except Exception:
            pass

        # Parameters
        self.declare_parameter('api_key', config_params['api_key'])
        self.declare_parameter('workspace_name', config_params['workspace_name'])
        self.declare_parameter('workflow_id', config_params['workflow_id'])

        # Store workspace and workflow for reuse
        self.workspace_name = self.get_parameter('workspace_name').value
        self.workflow_id = self.get_parameter('workflow_id').value

        # ROI parameters
        self.roi = {
            'x': config_params.get('roi_x', 0),
            'y': config_params.get('roi_y', 0),
            'width': config_params.get('roi_width', -1),  # -1 means full image width
            'height': config_params.get('roi_height', -1)  # -1 means full image height
        }

        # Initialize storage
        self.bridge = CvBridge()

        # --- NEW: last camera data caches (harmless if you already define them) ---
        self.color_image = getattr(self, 'color_image', None)
        self.depth_image = getattr(self, 'depth_image', None)
        self.camera_info = getattr(self, 'camera_info', None)
        self.last_color_stamp = getattr(self, 'last_color_stamp', None)

        # Initialize the Roboflow client
        self.api_key = self.get_parameter('api_key').value
        try:
            self.client = InferenceHTTPClient(
                api_url=config_params['api_url'],
                api_key=self.api_key
            )
            requests.packages.urllib3.disable_warnings()
            self.get_logger().info('Successfully initialized Roboflow client')

            # Preload model weights with a dummy inference
            self._warmup_model()

        except Exception as e:
            self.get_logger().error(f'Failed to initialize Roboflow client: {str(e)}')
            raise

        # Frame names from config
        self.camera_optical_frame = config_params.get('camera_optical_frame', 'camera_color_optical_frame')
        self.base_link_frame = config_params.get('base_link_frame', 'base_link')

        # Surface analysis parameters from config
        self._flatness_margin = config_params.get('flatness_margin', 0.2)
        self._normal_margin = config_params.get('normal_margin', 0.3)
        self._flatness_decay_constant = config_params.get('flatness_decay_constant', 0.01)
        self._normal_gradient_scale = config_params.get('normal_gradient_scale', 5.0)
        self._min_surface_points_flatness = config_params.get('min_surface_points_flatness', 10)
        self._min_surface_points_normal = config_params.get('min_surface_points_normal', 20)

        # Set up TF2
        self.tf_buffer = tf2_ros.Buffer()
        self.tf_listener = tf2_ros.TransformListener(self.tf_buffer, self)

        # QoS profile for camera
        self.qos_profile = QoSProfile(
            reliability=ReliabilityPolicy.BEST_EFFORT,
            history=HistoryPolicy.KEEP_LAST,
            depth=1
        )

        # Create subscribers (lambda-based, minimal)
        self.color_sub = self.create_subscription(
            Image, '/camera/camera/color/image_raw',
            lambda msg: (setattr(self, 'color_image', self.bridge.imgmsg_to_cv2(msg, 'bgr8')),
                         setattr(self, 'last_color_stamp', msg.header.stamp)),
            1
        )
        self.depth_sub = self.create_subscription(
            #Image, '/camera/camera/depth/image_rect_raw',
            Image, '/camera/camera/aligned_depth_to_color/image_raw',
            lambda msg: setattr(self, 'depth_image', self.bridge.imgmsg_to_cv2(msg, 'passthrough')),
            1
        )
        self.camera_info_sub = self.create_subscription(
            CameraInfo, '/camera/camera/color/camera_info',
            lambda msg: setattr(self, 'camera_info', msg),
            1
        )

        # Create service
        self.srv = self.create_service(
            DetectedObjects,
            'get_detections',
            self.detection_callback
        )
        # --- NEW: publisher for observation bundle ---
        self.obs_pub = self.create_publisher(DetectionObservation, '~/observation', 10)

        # (If you don't already have it)
        self.bridge = getattr(self, 'bridge', CvBridge())

        # Periodic camera feed for dashboard (2 Hz)
        self.create_timer(0.5, self._publish_live_observation)

        self.get_logger().info('Detection server initialized')

    def _publish_live_observation(self):
        """Publish camera image periodically for dashboard live view."""
        if self.color_image is None:
            return
        try:
            obs = DetectionObservation()
            obs.header.stamp = self.get_clock().now().to_msg()
            obs.header.frame_id = 'base_link'
            obs.color_image = self.bridge.cv2_to_imgmsg(self.color_image, encoding='bgr8')
            obs.detections = []
            obs.log = []
            self.obs_pub.publish(obs)
        except Exception:
            pass

    def _warmup_model(self):
        """Run a dummy inference to preload model weights"""
        try:
            self.get_logger().info('Preloading model weights...')

            # Create a small dummy image (faster than loading a real one)
            dummy_image = np.zeros((640, 640, 3), dtype=np.uint8)
            temp_warmup_path = '/tmp/warmup_image.png'
            cv2.imwrite(temp_warmup_path, dummy_image)

            # Run inference to load weights
            result = self.client.run_workflow(
                workspace_name=self.workspace_name,
                workflow_id=self.workflow_id,
                images={"image": temp_warmup_path},
                use_cache=False  # Don't cache the dummy result
            )

            # Clean up
            if os.path.exists(temp_warmup_path):
                os.remove(temp_warmup_path)

            self.get_logger().info('Model weights preloaded successfully')

        except Exception as e:
            self.get_logger().warn(f'Model warmup failed (non-critical): {str(e)}')
            # Don't raise - warmup failure shouldn't prevent node startup

    def is_rect_in_roi(self, x, y, width, height):
        """Check if a rectangle is inside the ROI"""
        # If ROI dimensions are -1, use full image dimensions
        roi_width = self.roi['width'] if self.roi['width'] != -1 else self.color_image.shape[1]
        roi_height = self.roi['height'] if self.roi['height'] != -1 else self.color_image.shape[0]

        # Calculate rectangle bounds
        rect_left = x - width//2
        rect_right = x + width//2
        rect_top = y - height//2
        rect_bottom = y + height//2

        # Calculate ROI bounds
        roi_right = self.roi['x'] + roi_width
        roi_bottom = self.roi['y'] + roi_height

        # Check if rectangle is completely inside ROI
        return (rect_left >= self.roi['x'] and rect_right <= roi_right and
                rect_top >= self.roi['y'] and rect_bottom <= roi_bottom)


    def get_point_3d(self, x, y, z):
        """Convert image point to 3D coordinates in base frame"""
        # Get camera intrinsics
        fx = self.camera_info.k[0]
        fy = self.camera_info.k[4]
        cx = self.camera_info.k[2]
        cy = self.camera_info.k[5]

        # Calculate 3D coordinates in camera frame
        camera_x = (x - cx) / fx * z
        camera_y = (y - cy) / fy * z
        camera_z = z

        # Transform to base frame
        point = geometry_msgs.msg.PointStamped()
        point.header.frame_id = "camera_color_optical_frame"
        point.header.stamp = self.get_clock().now().to_msg()
        point.point.x = camera_x
        point.point.y = camera_y
        point.point.z = camera_z

        try:
            transform = self.tf_buffer.lookup_transform(
                "base_link",
                "camera_color_optical_frame",
                rclpy.time.Time()
            )
            base_point = tf2_geometry_msgs.do_transform_point(point, transform)
            #return base_point.point.x, base_point.point.y, base_point.point.z  #original code
            return -base_point.point.x, -base_point.point.y, base_point.point.z #Mark's negation Sunday night
        except (tf2_ros.LookupException, tf2_ros.ConnectivityException,
                tf2_ros.ExtrapolationException) as e:
            self.get_logger().error(f'Transform error: {str(e)}')
            return None

    def get_physical_dimensions(self, x, y, width, height, depth):
        """Calculate physical width and height in meters using depth and camera intrinsics"""
        fx = self.camera_info.k[0]
        fy = self.camera_info.k[4]

        # Get depth at corners to account for potential depth variation
        left = x - width//2
        right = x + width//2
        top = y - height//2
        bottom = y + height//2

        # Ensure coordinates are within image bounds
        left = max(0, min(left, self.depth_image.shape[1]-1))
        right = max(0, min(right, self.depth_image.shape[1]-1))
        top = max(0, min(top, self.depth_image.shape[0]-1))
        bottom = max(0, min(bottom, self.depth_image.shape[0]-1))

        # Get average depth around the region for more stability
        region_depth = np.mean(self.depth_image[top:bottom+1, left:right+1]) / 1000.0
        if np.isnan(region_depth) or region_depth <= 0:
            region_depth = depth  # fallback to center depth if region is invalid

        # Calculate physical dimensions using similar triangles
        physical_width = (width * region_depth) / fx
        physical_height = (height * region_depth) / fy

        return physical_width, physical_height

    def estimate_surface_flatness(self, x, y, width, height):
        """
        Calculate surface flatness score from depth variance.
        Lower variance = flatter surface = better for suction.

        Returns: flatness score 0-1 (1 = perfectly flat)
        """
        # Define region (slightly smaller than bbox to avoid edges)
        margin = getattr(self, '_flatness_margin', 0.2)  # Use center 60% of detection
        x1 = max(0, int(x - width * (0.5 - margin)))
        x2 = min(self.depth_image.shape[1], int(x + width * (0.5 - margin)))
        y1 = max(0, int(y - height * (0.5 - margin)))
        y2 = min(self.depth_image.shape[0], int(y + height * (0.5 - margin)))

        if x2 <= x1 or y2 <= y1:
            return 0.0

        # Extract depth region
        depth_region = self.depth_image[y1:y2, x1:x2].astype(np.float32) / 1000.0

        # Filter invalid depths
        valid_depths = depth_region[(depth_region > 0) & np.isfinite(depth_region)]

        if len(valid_depths) < getattr(self, '_min_surface_points_flatness', 10):  # Need enough points
            return 0.0

        # Calculate flatness from standard deviation
        depth_std = np.std(valid_depths)

        # Convert to score: 0mm std = 1.0, 10mm std = 0.0
        decay = getattr(self, '_flatness_decay_constant', 0.01)
        flatness_score = np.exp(-depth_std / decay)

        return float(flatness_score)

    def estimate_surface_normal(self, x, y, width, height):
        """
        Estimate if surface is horizontal using depth gradients.

        Returns: normal score 0-1 (1 = perfectly horizontal)
        """
        # Use center region
        margin = getattr(self, '_normal_margin', 0.3)
        x1 = max(0, int(x - width * (0.5 - margin)))
        x2 = min(self.depth_image.shape[1], int(x + width * (0.5 - margin)))
        y1 = max(0, int(y - height * (0.5 - margin)))
        y2 = min(self.depth_image.shape[0], int(y + height * (0.5 - margin)))

        if x2 <= x1 or y2 <= y1:
            return 0.5  # Unknown, return neutral

        # Get depth region in meters
        depth_region = self.depth_image[y1:y2, x1:x2].astype(np.float32) / 1000.0

        # Calculate gradients
        valid_mask = (depth_region > 0) & np.isfinite(depth_region)
        if np.sum(valid_mask) < getattr(self, '_min_surface_points_normal', 20):
            return 0.5  # Not enough data

        # Use Sobel to estimate gradients
        grad_x = cv2.Sobel(depth_region, cv2.CV_32F, 1, 0, ksize=3)
        grad_y = cv2.Sobel(depth_region, cv2.CV_32F, 0, 1, ksize=3)

        # Get camera intrinsics
        fx = self.camera_info.k[0]
        fy = self.camera_info.k[4]

        # Normalize gradients
        grad_x_norm = grad_x[valid_mask] * fx
        grad_y_norm = grad_y[valid_mask] * fy

        # Small gradients = horizontal surface
        avg_gradient = np.sqrt(np.mean(grad_x_norm**2 + grad_y_norm**2))

        # Convert to score
        grad_scale = getattr(self, '_normal_gradient_scale', 5.0)
        normal_score = np.exp(-avg_gradient * grad_scale)

        return float(normal_score)

    def detection_callback(self, request, response):

        self.get_logger().info('------------------------------------------')
        if self.color_image is None or self.depth_image is None or self.camera_info is None:
            response.success = False
            response.message = "Not all camera data available"
            return response

        try:
            # Save color image temporarily
            temp_path = os.path.abspath('temp_image.png')
            cv2.imwrite(temp_path, self.color_image)
            self.get_logger().debug(f"Image exists: {os.path.exists('temp_image.png')}")
            if os.path.exists('temp_image.png'):
                self.get_logger().info(f"Image size: {os.path.getsize('temp_image.png')}")
            else:
                self.get_logger().info("Image does not exist, cannot get size.")

            # Run inference using the workflow method
            result = self.client.run_workflow(
                workspace_name=self.workspace_name,
                workflow_id=self.workflow_id,
                images={"image": temp_path},
                use_cache=True
            )

            # Save result to a json file for debugging
            import json
            with open('inference_result.json', 'w') as f:
                json.dump(result, f, indent=4)

            # Process predictions
            if not result or len(result) == 0:
                response.success = False
                response.message = "Empty result from API"
                self.get_logger().info(response.message)
                return response

            if ('predictions' not in result[0] or
                'predictions' not in result[0]['predictions'] or
                'predictions' not in result[0]['predictions']):
                response.success = False
                response.message = "Invalid predictions format in API response"
                self.get_logger().info(response.message)
                return response

            predictions = result[0]['predictions']['predictions']
            if not predictions:
                response.success = False
                response.message = "--returning 0 detections, no predictions found by inference server"
                self.get_logger().info(response.message)
                return response
            self.get_logger().info(f'Number of predictions: {len(predictions)}')

            # Sort predictions by confidence if confidence exists
            if predictions and 'confidence' in predictions[0]:
                predictions = sorted(predictions, key=lambda x: x['confidence'], reverse=True)

            # Process each prediction
            filtered_count = 0
            for pred in predictions:
                x = int(pred['x'])
                y = int(pred['y'])
                width = int(pred['width'])
                height = int(pred['height'])

                # Skip if not in ROI
                if not self.is_rect_in_roi(x, y, width, height):
                    #log that the detection is skipped due to ROI
                    self.get_logger().info(f'Skipping detection at ({x}, {y}) - outside ROI')
                    continue

                # Get depth at center
                center_x = x
                center_y = y

                if (center_y >= self.depth_image.shape[0] or
                    center_x >= self.depth_image.shape[1]):
                    self.get_logger().info(f'Skipping detection at ({x}, {y})  due to image shape ({self.depth_image.shape})')
                    continue

                depth = float(self.depth_image[center_y, center_x]) / 1000.0

                if depth <= 0 or np.isnan(depth):
                    #log that the detection is skipped due to invalid depth show depth value
                    self.get_logger().info(f'Skipping detection at ({x}, {y}) due to invalid depth: {depth}')
                    continue

                # Get 3D coordinates
                base_coords = self.get_point_3d(center_x, center_y, depth)
                if base_coords is None:
                    #log that the detection is skipped due to get_point_3d failure
                    self.get_logger().info(f'Skipping detection at ({x}, {y}) - get_point_3d() failed')
                    continue

                # Calculate physical dimensions
                physical_width, physical_height = self.get_physical_dimensions(
                    x, y, width, height, depth
                )

                # Calculate surface quality scores for suction picking
                flatness_score = self.estimate_surface_flatness(x, y, width, height)
                normal_score = self.estimate_surface_normal(x, y, width, height)

                # Create a Detection message and add to response
                detection = Detection()
                detection.class_id = str(pred.get('class', 'unknown'))
                detection.confidence = float(pred.get('confidence', 1.0))
                detection.rect_x = x - width//2  # Convert center to top-left
                detection.rect_y = y - height//2
                detection.rect_width = width
                detection.rect_height = height
                detection.center_x = float(x)
                detection.center_y = float(y)
                detection.depth = depth
                detection.base_x = base_coords[0]
                detection.base_y = base_coords[1]
                detection.base_z = base_coords[2]
                detection.physical_width = physical_width
                detection.physical_height = physical_height
                detection.flatness_score = flatness_score
                detection.normal_score = normal_score

                # Add to response
                response.detections.append(detection)
                filtered_count += 1

            self.get_logger().info(f"--returning {filtered_count} detections after ROI filtering--")
            response.success = True
            # --- NEW: publish observation bundle without changing existing flow ---
            try:
                if self.color_image is not None:
                    color_msg = self.bridge.cv2_to_imgmsg(self.color_image, encoding='bgr8')
                    color_msg.header.stamp = self.last_color_stamp if self.last_color_stamp else self.get_clock().now().to_msg()
                    color_msg.header.frame_id = 'camera_color_optical_frame'
                else:
                    color_msg = Image()  # empty if not available

                cloud_msg = self._depth_to_pointcloud2(self.depth_image, self.camera_info, frame_id='camera_color_optical_frame', stride=4)
                if cloud_msg is None:
                    cloud_msg = PointCloud2()  # empty if not available

                obs = DetectionObservation()
                obs.header.stamp = self.get_clock().now().to_msg()
                obs.header.frame_id = 'base_link'  # bundle context; sub-fields keep their own frames
                obs.detections = list(response.detections)  # reuse exactly what you computed
                obs.color_image = color_msg
                obs.depth_cloud = cloud_msg

            except Exception as _e:
                # Do not change existing behavior; just log if publish fails
                self.get_logger().warn(f'Observation publish failed: {_e}')

            response.message = f"Success: Found {filtered_count} objects in ROI"

        except Exception as e:
            response.success = False
            response.message = f"Error processing detections: {str(e)}"
            self.get_logger().error(f'Detection error: {str(e)}')

        #package and publish observation
        try:
            obs.log = []
            self.obs_pub.publish(obs)
        except Exception as _e:
            self.get_logger().warn(f'Observation publish failed: {_e}')

        return response

def main(args=None):
    from cypick.singleton import acquire_lock
    acquire_lock('detection_server')
    rclpy.init(args=args)
    node = DetectionServer()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()

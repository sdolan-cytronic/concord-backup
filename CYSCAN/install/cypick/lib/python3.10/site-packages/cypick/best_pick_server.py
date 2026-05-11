#!/usr/bin/env python3

import os
from ament_index_python import get_package_share_directory
import rclpy
from rclpy.node import Node
from cypick_msgs.srv import DetectedObjects
from cypick_msgs.msg import Detection
from cypick_msgs.srv import BestPick
import time
import yaml

# For log publishing to observer
from std_msgs.msg import Header
from cypick_msgs.msg import BestPickObservation
from geometry_msgs.msg import Pose


class BestPickServer(Node):
    def __init__(self):
        super().__init__('best_pick_server')
        from cypick.version import log_version_banner
        log_version_banner(self)

        # Load unified system config
        config_file_path = os.path.join(
            get_package_share_directory('cypick'),
            'config',
            'system_config.yaml'
        )
        try:
            with open(config_file_path, 'r') as file:
                full_config = yaml.safe_load(file)
        except Exception as e:
            self.get_logger().error(f'Failed to load config file: {e}')
            raise

        # Build flat config dict this node expects (workspace limits, end_effector_width)
        ws_cfg = full_config.get('workspace', {})
        motion_cfg = full_config.get('robot_motion', {})
        self.config = {
            'end_effector_width': motion_cfg.get('end_effector_width', 0.050),
            'floor': ws_cfg.get('floor', -0.204),
            'ceiling': ws_cfg.get('ceiling', 0.23),
            'x_min_limit': ws_cfg.get('x_min_limit', -0.273),
            'x_max_limit': ws_cfg.get('x_max_limit', 0.269),
            'y_min_limit': ws_cfg.get('y_min_limit', 0.424),
            'y_max_limit': ws_cfg.get('y_max_limit', 0.742),
        }

        # Client for detection service
        self.detection_client = self.create_client(DetectedObjects, 'get_detections')
        while not self.detection_client.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('Detection service not available, waiting...')
        self.get_logger().info('Detection service is available')

        # Best pick service
        self.best_pick_srv = self.create_service(
            BestPick,
            'get_best_pick',
            self.get_best_pick_callback
        )
        self.get_logger().info('Best pick server ready on "get_best_pick"')

        # Size gate parameters
        self.expected_width = 0.0
        self.expected_length = 0.0
        self.tolerance_pct = 0.0
        self.units = ''

        # Observation publisher
        self.obs_pub = self.create_publisher(BestPickObservation, '~/observation', 10)

    # ---------------- Service ----------------
    def get_best_pick_callback(self, request: BestPick.Request, response: BestPick.Response):
        self.get_logger().info('------------------------------------------')
        self.get_logger().info(
            f'Best-pick request: ew={getattr(request,"expected_width",0.0)}, '
            f'el={getattr(request,"expected_length",0.0)}, '
            f'tol={getattr(request,"tolerance_pct",0.0)}, '
            f'units="{getattr(request,"units","")}"'
        )

        # Store size gate parameters
        self.expected_width = getattr(request, 'expected_width', 0.0)
        self.expected_length = getattr(request, 'expected_length', 0.0)
        self.tolerance_pct = getattr(request, 'tolerance_pct', 0.0)
        self.units = getattr(request, 'units', '')

        # 1) Call detection service
        try:
            det_resp = self.call_detection_service_sync()
        except Exception as e:
            self.get_logger().warn(f'Error calling detection service: {e}')
            response.success = False
            response.message = f'Error: {e}'
            response.detection = Detection()
            return response

        if not det_resp or not det_resp.success:
            response.success = False
            response.message = getattr(det_resp, 'message', 'Detection failed')
            self.get_logger().warn(f'Detection service failed: {response.message}')
            response.detection = Detection()
            return response

        if not det_resp.detections:
            response.success = False
            response.message = 'No suitable objects found'
            self.get_logger().warn('--no predictions found, returning failure')
            response.detection = Detection()
            return response

        # 2) Filter by safety and dimension checks
        self.get_logger().info(f'Got {len(det_resp.detections)} detections, filtering...')
        safe_detections = []
        fail_reasons = []
        for d in det_resp.detections:
            reason = self.safety_check_reason(d.base_x, d.base_y, d.base_z)
            if reason:
                fail_reasons.append(f'{d.class_id}@({d.base_x:.3f},{d.base_y:.3f},{d.base_z:.3f}): {reason}')
                continue
            reason = self.dimension_check_reason(d)
            if reason:
                fail_reasons.append(f'{d.class_id}@({d.base_x:.3f},{d.base_y:.3f},{d.base_z:.3f}): {reason}')
                continue
            safe_detections.append(d)

        if not safe_detections:
            response.success = False
            reasons_str = '; '.join(fail_reasons)
            response.message = f'No detections passed checks ({len(det_resp.detections)} rejected): {reasons_str}'
            self.get_logger().warn(response.message)
            response.detection = Detection()
            return response

        # 3) Pick the highest item (max base_z = most accessible from above)
        best = max(safe_detections, key=lambda d: d.base_z)

        # Populate pose field from base_x/y/z
        best.pose = Pose()
        best.pose.position.x = float(best.base_x)
        best.pose.position.y = float(best.base_y)
        best.pose.position.z = float(best.base_z)
        best.pose.orientation.w = 1.0

        response.success = True
        response.message = 'Best pick found'
        response.detection = best
        self.get_logger().info(
            f'Best pick: ({best.base_x:.3f}, {best.base_y:.3f}, {best.base_z:.3f}), '
            f'conf={best.confidence:.3f}, {len(safe_detections)} safe of {len(det_resp.detections)} total'
        )
        return response

    def call_detection_service_sync(self):
        """Call the detection service using a temporary node"""
        self.get_logger().info('Requesting object detections...')
        temp_node_name = f'temp_detection_client_{int(time.time())}'

        try:
            temp_node = Node(temp_node_name)
            temp_client = temp_node.create_client(DetectedObjects, '/get_detections')

            if not temp_client.wait_for_service(timeout_sec=5.0):
                raise RuntimeError("Detection service not available")

            request = DetectedObjects.Request()
            future = temp_client.call_async(request)

            timeout_count = 0
            while not future.done() and timeout_count < 200:
                rclpy.spin_once(temp_node, timeout_sec=0.1)
                timeout_count += 1

            if not future.done():
                raise TimeoutError("Detection service call timed out")

            result = future.result()
            self.get_logger().info('Got detection response successfully')
            temp_node.destroy_node()
            return result

        except Exception as e:
            self.get_logger().error(f'Error in detection service call: {str(e)}')
            raise

    def safety_check(self, x, y, z):
        return self.safety_check_reason(x, y, z) is None

    def safety_check_reason(self, x, y, z):
        """Return failure reason string, or None if safe."""
        g = self.config.get('end_effector_width', 0.050) / 2.0
        if z < self.config['floor']:
            return f'Z {z:.3f} < floor {self.config["floor"]:.3f}'
        if z > self.config['ceiling']:
            return f'Z {z:.3f} > ceiling {self.config["ceiling"]:.3f}'
        if x + g > self.config['x_max_limit']:
            return f'X {x:.3f} > x_max {self.config["x_max_limit"]:.3f}'
        if x - g < self.config['x_min_limit']:
            return f'X {x:.3f} < x_min {self.config["x_min_limit"]:.3f}'
        if y - g < self.config['y_min_limit']:
            return f'Y {y:.3f} < y_min {self.config["y_min_limit"]:.3f}'
        if y + g > self.config['y_max_limit']:
            return f'Y {y:.3f} > y_max {self.config["y_max_limit"]:.3f}'
        return None

    def dimension_check(self, detection):
        return self.dimension_check_reason(detection) is None

    def dimension_check_reason(self, detection):
        """Return failure reason string, or None if dimensions OK."""
        if self.expected_width <= 0.0 or self.units not in ['mm', 'in', 'm']:
            return None  # Size gate disabled

        if self.units == 'mm':
            exp_w = self.expected_width / 1000.0
            exp_l = self.expected_length / 1000.0
        elif self.units == 'in':
            exp_w = self.expected_width * 0.0254
            exp_l = self.expected_length * 0.0254
        else:
            exp_w = self.expected_width
            exp_l = self.expected_length

        tolerance = self.tolerance_pct / 100.0
        expected_sorted = sorted([exp_w, exp_l])
        physical_sorted = sorted([detection.physical_width, detection.physical_height])

        min_match = abs(physical_sorted[0] - expected_sorted[0]) <= (expected_sorted[0] * tolerance)
        max_match = abs(physical_sorted[1] - expected_sorted[1]) <= (expected_sorted[1] * tolerance)

        if not (min_match and max_match):
            return (f'size ({physical_sorted[0]:.3f}x{physical_sorted[1]:.3f}m) '
                    f'!= expected ({expected_sorted[0]:.3f}x{expected_sorted[1]:.3f}m) tol={tolerance:.1%}')
        return None


def main(args=None):
    from cypick.singleton import acquire_lock
    acquire_lock('best_pick_server')
    rclpy.init(args=args)
    node = BestPickServer()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()

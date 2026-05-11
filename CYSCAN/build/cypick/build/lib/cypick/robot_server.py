#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from geometry_msgs.msg import PoseStamped
from std_msgs.msg import String, Bool
from std_srvs.srv import Trigger, SetBool
from cypick_msgs.srv import MoveRobot  # request.target_pose: PoseStamped
import yaml
import os
from ament_index_python.packages import get_package_share_directory
#from order.robot_move_controller import RobotMoveController
import socket
import time
#from cypick.robot_urscript_generator import generate_original_complete_bin_to_tote_move_script
import cypick.robot_urscript_generator


class RobotServerNode(Node):

    # Fallback defaults (used only if config key is missing)
    _DEFAULT_ROBOT_IP = '192.168.203.105'
    _DEFAULT_URSCRIPT_PORT = 30002
    _DEFAULT_CONNECTION_CHECK_RATE_HZ = 1.0

    def __init__(self):
        super().__init__('robot_server_node')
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
                self.full_config = yaml.safe_load(file)
        except FileNotFoundError:
            raise FileNotFoundError(f"Config file not found: {config_file_path}")
        except yaml.YAMLError as exc:
            raise ValueError(f"Error parsing config file: {exc}")

        # Build a flat config dict that the rest of this node and urscript_generator expect
        net_cfg = self.full_config.get('network', {})
        motion_cfg = self.full_config.get('robot_motion', {})
        ws_cfg = self.full_config.get('workspace', {})
        wp_cfg = self.full_config.get('waypoints', {})
        search_cfg = self.full_config.get('search', {})
        sg_cfg = self.full_config.get('size_gate', {})
        io_cfg = self.full_config.get('io_pins', {})
        urs_cfg = self.full_config.get('urscript_gen', {})

        self.config = {}
        # network
        self.config['robot_ip'] = net_cfg.get('robot_ip', self._DEFAULT_ROBOT_IP)
        # robot_motion
        self.config['max_acc'] = motion_cfg.get('max_acc', 0.90)
        self.config['max_vel'] = motion_cfg.get('max_vel', 2.00)
        self.config['approach_height'] = motion_cfg.get('approach_height', 0.03)
        self.config['pick_suction_on_get_grip_delay_time'] = motion_cfg.get('pick_suction_on_get_grip_delay_time', 0.2)
        self.config['drop_suction_off_delay_time'] = motion_cfg.get('drop_suction_off_delay_time', 0.1)
        self.config['drop_height'] = motion_cfg.get('drop_height', 0.05)
        self.config['sleep_time'] = motion_cfg.get('sleep_time', 0.2)
        self.config['end_effector_width'] = motion_cfg.get('end_effector_width', 0.050)
        # workspace
        self.config['x_min_limit'] = ws_cfg.get('x_min_limit', -0.273)
        self.config['x_max_limit'] = ws_cfg.get('x_max_limit', 0.269)
        self.config['y_min_limit'] = ws_cfg.get('y_min_limit', 0.424)
        self.config['y_max_limit'] = ws_cfg.get('y_max_limit', 0.742)
        self.config['ceiling'] = ws_cfg.get('ceiling', 0.23)
        self.config['floor'] = ws_cfg.get('floor', -0.204)
        self.config['tote_x_min_limit'] = ws_cfg.get('tote_x_min_limit', -0.266)
        self.config['tote_x_max_limit'] = ws_cfg.get('tote_x_max_limit', 0.268)
        self.config['tote_y_min_limit'] = ws_cfg.get('tote_y_min_limit', -0.1)
        self.config['tote_y_max_limit'] = ws_cfg.get('tote_y_max_limit', 0.73)
        self.config['tote_z_max_limit'] = ws_cfg.get('tote_z_max_limit', 1.9)
        self.config['tote_z_min_limit'] = ws_cfg.get('tote_z_min_limit', -0.266)
        # waypoints
        self.config['return_pose'] = wp_cfg.get('return_pose', {'x': 0.371, 'y': -0.226, 'z': 0.106})
        self.config['home_pose'] = wp_cfg.get('home_pose', {'x': 0.325, 'y': 0.344, 'z': 0.439})
        self.config['safe_high_bin_center_pose'] = wp_cfg.get('safe_high_bin_center_pose', {'x': 0.017, 'y': 0.494, 'z': 0.439})
        self.config['safe_high_outside_port_diagonal_to_tote_pose'] = wp_cfg.get('safe_high_outside_port_diagonal_to_tote_pose', {'x': 0.345, 'y': 0.344, 'z': 0.238})
        self.config['destination_tote_pose'] = wp_cfg.get('destination_tote_pose', {'x': 0.391, 'y': -0.226, 'z': 0.158})
        self.config['default_orientation'] = wp_cfg.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
        # search
        self.config['max_penetration_depth'] = search_cfg.get('max_penetration_depth', 0.03)
        self.config['search_step_size'] = search_cfg.get('search_step_size', 0.005)
        self.config['search_velocity'] = search_cfg.get('search_velocity', 0.03)
        # size_gate
        self.config['size_gate_units'] = sg_cfg.get('size_gate_units', 'mm')
        self.config['size_gate_tolerance_pct'] = sg_cfg.get('size_gate_tolerance_pct', 12.5)
        # io_pins -- pass through for urscript_generator
        self.config['vacuum_output'] = io_cfg.get('vacuum_output', 4)
        self.config['autobag_cycle_output'] = io_cfg.get('autobag_cycle_output', 0)
        self.config['autobag_ready_input'] = io_cfg.get('autobag_ready_input', 0)
        self.config['autobag_error_input'] = io_cfg.get('autobag_error_input', 1)
        self.config['suction_sensor_tool_pin'] = io_cfg.get('suction_sensor_tool_pin', 1)
        self.config['robot_moving_rtde_register'] = io_cfg.get('robot_moving_rtde_register', 12)
        self.config['robot_in_or_over_bin_rtde_register'] = io_cfg.get('robot_in_or_over_bin_rtde_register', 13)
        # urscript_gen
        self.config['urscript_jog_acc'] = urs_cfg.get('jog_acc', 0.5)
        self.config['urscript_jog_vel'] = urs_cfg.get('jog_vel', 0.25)
        self.config['urscript_blend_radius_large'] = urs_cfg.get('blend_radius_large', 0.2)
        self.config['urscript_blend_radius_medium'] = urs_cfg.get('blend_radius_medium', 0.15)
        self.config['urscript_blend_radius_small'] = urs_cfg.get('blend_radius_small', 0.1)
        self.config['urscript_vacuum_start_delay'] = urs_cfg.get('vacuum_start_delay', 0.1)
        self.config['urscript_autobag_cycle_pulse_duration'] = urs_cfg.get('autobag_cycle_pulse_duration', 2.0)
        self.config['urscript_autobag_poll_sleep'] = urs_cfg.get('autobag_poll_sleep', 0.1)

        ## Initialize RobotMoveController first to get config
        #try:
        #    self.robot_controller = RobotMoveController(config_file_path)
        #    self.config = self.robot_controller.config
        #    self.get_logger().info('RobotMoveController initialized successfully')
        #except Exception as e:
        #    self.get_logger().error(f'Failed to initialize RobotMoveController: {e}')
        #    exit(1)

        # Get robot IP from config or use default
        self.robot_ip = self.config.get("robot_ip", self._DEFAULT_ROBOT_IP)
        self.URSCRIPT_PORT = net_cfg.get('urscript_port', self._DEFAULT_URSCRIPT_PORT)
        self.CONNECTION_CHECK_RATE_HZ = motion_cfg.get('connection_check_rate_hz', self._DEFAULT_CONNECTION_CHECK_RATE_HZ)

        # Connection state tracking
        self.socket_connected = False
        self.last_socket_connected = False
        self.urscript_socket = None
        self.reconnect_attempts = 0

        # Subscribe to robot readiness topic
        self.robot_ready_sub = self.create_subscription(Bool, '/robot_ready', self.robot_ready_callback, 10)
        self.robot_ready = False   #store value from /robot_ready topic)

        # Publisher for URscript socket connection health
        self.robot_ok_for_command_pub = self.create_publisher(Bool, '/robot_ok_for_command', 10)

        # Attempt initial socket connection (non-blocking)
        self.attempt_connect_socket()
        self.connection_timer = self.create_timer(1.0 / self.CONNECTION_CHECK_RATE_HZ, self.check_connections_callback)

        # Services
        # -pose required
        self.create_service(MoveRobot, '/move_robot', self.move_robot_callback)      #backwards compatible to pre-Oct 24
        self.create_service(MoveRobot, '/robot_arm_move_from_home_to_bin_pick', self.cb_move_from_home_to_bin_pick)
        self.create_service(MoveRobot, '/robot_arm_move_from_bin_thru_home_to_tote', self.cb_move_from_bin_thru_home_to_tote)
        self.create_service(MoveRobot, '/robot_arm_move_from_tote_thru_home_to_pick_from_bin', self.cb_move_from_tote_thru_home_to_repick_from_bin)
        # -pose required -later for induction
        self.create_service(MoveRobot, '/robot_arm_move_from_home_to_tote', self.cb_robot_arm_move_from_home_to_tote)

        # -no pose -just use 'Trigger' (service type provided in the std_srvs package. has empty request, returns bool success + message)
        self.create_service(Trigger, '/robot_arm_drop_item', self.cb_drop_item)
        self.create_service(Trigger, '/robot_arm_drop_item_into_autobagger', self.cb_drop_item_into_autobagger)
        self.create_service(Trigger, '/robot_arm_move_from_tote_to_home_position', self.cb_move_from_tote_to_home_position)
        self.create_service(Trigger, '/robot_arm_move_from_bin_to_home_position', self.cb_move_from_bin_to_home_position)
        self.create_service(Trigger, '/robot_arm_cycle_autobagger', self.cb_cycle_autobagger)

        # Jog - no safety checks, for pendant/UI use
        self.create_service(MoveRobot, '/robot_jog_relative', self.cb_jog_relative)

        # Suction on/off
        self.create_service(Trigger, '/suction_on', self.cb_suction_on)
        self.create_service(Trigger, '/suction_off', self.cb_suction_off)

        self.get_logger().info('Robot server ready with 13 services')


    def robot_ready_callback(self, msg):
        """Callback for /robot_ready topic"""
        self.robot_ready = msg.data


    def attempt_connect_socket(self):
        """Attempt to connect URScript socket"""
        try:
            self.get_logger().info(f'Attempting to connect URScript socket at {self.robot_ip}:{self.URSCRIPT_PORT}...')

            # Clean up any existing socket
            if self.urscript_socket is not None:
                try:
                    self.urscript_socket.close()
                except:
                    pass
                self.urscript_socket = None

            # Attempt new connection
            self.urscript_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            self.urscript_socket.settimeout(self.config.get('socket_timeout', 2.0))
            self.urscript_socket.connect((self.robot_ip, self.URSCRIPT_PORT))
            self.socket_connected = True
            self.get_logger().info('Successfully connected URScript socket')

        except Exception as e:
            self.get_logger().error(f'URScript socket connection failed: {e}')
            self.socket_connected = False
            if self.urscript_socket:
                try:
                    self.urscript_socket.close()
                except:
                    pass
                self.urscript_socket = None


    def test_socket(self):
        """Test if socket is actually working by sending a harmless command"""
        if self.urscript_socket is None:
            return False

        try:
            # Send a harmless comment as a test
            test_script = "# socket test\n"
            bytes_sent = self.urscript_socket.send(test_script.encode())
            if bytes_sent == 0:
                self.get_logger().warn('Socket test failed: 0 bytes sent')
                return False
            self.get_logger().debug('Socket test successful')
            return True
        except socket.error as e:
            self.get_logger().warn(f'Socket test failed: {e}')
            return False


    def check_connections_callback(self):
        """Periodically check connection health and attempt reconnection if needed"""
        # Test socket to see if it's actually working
        if self.urscript_socket is not None:
            socket_works = self.test_socket()
            if not socket_works:
                self.get_logger().warn('Socket test failed, marking as disconnected')
                self.socket_connected = False
                try:
                    self.urscript_socket.close()
                except:
                    pass
                self.urscript_socket = None
        else:
            self.socket_connected = False

        # Log socket connection state changes
        if self.socket_connected and not self.last_socket_connected:
            self.get_logger().info("URScript socket connection is UP")
        elif not self.socket_connected and self.last_socket_connected:
            self.get_logger().warn("URScript socket connection is DOWN")
        self.last_socket_connected = self.socket_connected

        # Attempt reconnection if socket is down (with backoff)
        if not self.socket_connected:
            self.reconnect_attempts += 1
            # Only try reconnecting every 2 seconds to avoid spam
            if self.reconnect_attempts % max(1, int(2 * self.CONNECTION_CHECK_RATE_HZ)) == 1:
                self.attempt_connect_socket()
        else:
            self.reconnect_attempts = 0

        # Publish overall connection state
        self.robot_ok_for_command_pub.publish(Bool(data=self.socket_connected))


    def ensure_socket_connected(self):
        """Ensure socket is connected and working, attempt reconnection if needed"""
        if self.urscript_socket is None:
            self.get_logger().warn('Socket is None, attempting to reconnect...')
            self.attempt_connect_socket()
            return self.socket_connected

        # Test if socket actually works
        if not self.test_socket():
            self.get_logger().warn('Socket test failed, reconnecting...')
            self.socket_connected = False
            try:
                self.urscript_socket.close()
            except:
                pass
            self.urscript_socket = None
            self.attempt_connect_socket()

            # Wait for robot ready after reconnection
            if self.socket_connected:
                self.get_logger().info('Socket reconnected, waiting for robot to be ready...')
                timeout = time.monotonic() + self.config.get('reconnect_wait_timeout', 5.0)
                while time.monotonic() < timeout:
                    if self.robot_ready:
                        self.get_logger().info('Robot is ready')
                        return True
                    time.sleep(0.1)
                self.get_logger().warn('Robot not ready after reconnection timeout')
                return False

            return self.socket_connected

        return True

    def _send_script(self, script: str):
        if not self.ensure_socket_connected():
            return False, 'URScript socket not connected'
        try:
            #self.get_logger().info('--- URScript ---\n' + script + '\n---------------')
            bytes_sent = self.urscript_socket.send(script.encode())
            if bytes_sent <= 0:
                raise RuntimeError('socket send returned 0')
            return True, f'Successfully sent URscript as {bytes_sent} bytes to socket'
        except socket.error as e:
            self.get_logger().error(f'Socket error attempting to send URscript: {e}')
            try:
                if self.urscript_socket:
                    self.urscript_socket.close()
            except Exception:
                pass
            self.urscript_socket = None
            self.socket_connected = False
            return False, f'send error: {e}'

    # ==========================
    # Pose extraction & safety
    # ==========================
    def _pose_from_req(self, req: MoveRobot.Request):
        ps: PoseStamped = req.target_pose
        x, y, z = ps.pose.position.x, ps.pose.position.y, ps.pose.position.z
        # Orientation from config
        ori = self.config.get('default_orientation', {'rx': -3.14159, 'ry': -0.265, 'rz': 0.0})
        return {'x': x, 'y': y, 'z': z, 'rx': ori['rx'], 'ry': ori['ry'], 'rz': ori['rz']}


    def safety_check_pio_port_coords(self, x, y, z):
        """Is target X,Y,Z within the bin limits?"""
        gripper_width =self.config['end_effector_width']/2.0   # 0.025  # 25mm half-width of suction gripper

        if z < self.config['floor']:
            self.get_logger().warn(f'Z position {z:.3f} below floor limit {self.config["floor"]:.3f}')
            return False

        if z > self.config['ceiling']:
            self.get_logger().warn(f'Z position {z:.3f} above ceiling limit {self.config["ceiling"]:.3f}')
            return False

        if x - gripper_width < self.config['x_min_limit']:
            self.get_logger().warn(f'X position {x:.3f} below minimum limit')
            return False

        if x + gripper_width > self.config['x_max_limit']:
            self.get_logger().warn(f'X position {x:.3f} above maximum limit')
            return False

        if y - gripper_width < self.config['y_min_limit']:
            self.get_logger().warn(f'Y position {y:.3f} below minimum limit')
            return False

        if y + gripper_width > self.config['y_max_limit']:
            self.get_logger().warn(f'Y position {y:.3f} above maximum limit')
            return False

        return True


    def safety_check_dest_tote_coords(self, x, y, z):
        """Is target X,Y,Z within the tote limits?"""
        return True  #TODO temp disable since values not measured yet
        gripper_width =self.config['end_effector_width']/2.0   # 0.025  # 25mm half-width of suction gripper

        if z < self.config['tote_z_min_limit']:
            self.get_logger().warn(f'Z position {z:.3f} below tote floor limit {self.config["tote_z_min_limit"]:.3f}')
            return False

        if z > self.config['tote_z_max_limit']:
            self.get_logger().warn(f'Z position {z:.3f} above tote ceiling limit {self.config["tote_z_max_limit"]:.3f}')
            return False

        if x - gripper_width < self.config['tote_x_min_limit']:
            self.get_logger().warn(f'X position {x:.3f} below tote minimum limit')
            return False

        if x + gripper_width > self.config['tote_x_max_limit']:
            self.get_logger().warn(f'X position {x:.3f} above tote maximum limit')
            return False

        if y - gripper_width < self.config['tote_y_min_limit']:
            self.get_logger().warn(f'Y position {y:.3f} below tote minimum limit')
            return False

        if y + gripper_width > self.config['tote_y_max_limit']:
            self.get_logger().warn(f'Y position {y:.3f} above tote maximum limit')
            return False

        return True


    # ==========================
    #  original pre-oct 24 Service callback with single complete URscript
    # ==========================
    def move_robot_callback(self, request, response: MoveRobot.Response):
        """Full single motion URscript prior to Oct 25 -Service callback for moving the robot to a target pose"""
        self.get_logger().info(f'------ received service request /move_robot'
                              f' to ({request.target_pose.pose.position.x:.3f}, '
                              f'{request.target_pose.pose.position.y:.3f}, {request.target_pose.pose.position.z:.3f})')

        # source pose -where to get item from (bin)
        source_pick_pose = self._pose_from_req(request)
        # Perform safety check on port (bin) X,Y,Z coordinates so we don't hit the bin walls
        if not self.safety_check_pio_port_coords(source_pick_pose['x'], source_pick_pose['y'], source_pick_pose['z']):
            response.success, response.message = False, 'target pose failed safety bounds'
            self.get_logger().warn(response.message)
            return response

        # destination (drop-off) pose (tote)
        #TODO -get from service request in future version
        destination_drop_pose = {
            'x': self.config['destination_tote_pose']['x'],
            'y': self.config['destination_tote_pose']['y'],
            'z': self.config['destination_tote_pose']['z'],
            'rx': self.config.get('default_orientation', {}).get('rx', -3.14159),
            'ry': self.config.get('default_orientation', {}).get('ry', -0.265),
            'rz': self.config.get('default_orientation', {}).get('rz', 0.0)
        }
        # Perform safety check on dest (tote) X,Y,Z coordinates so we don't hit anything
        if not self.safety_check_dest_tote_coords(destination_drop_pose['x'], destination_drop_pose['y'], destination_drop_pose['z']):
            response.success, response.message = False, 'dest dropoff (tote) pose failed safety bounds'
            self.get_logger().warn(response.message)
            return response

        self.get_logger().info(f"Moving from source bin pick pose of ({source_pick_pose['x']:.3f}, "
                f"{source_pick_pose['y']:.3f}, {source_pick_pose['z']:.3f})")
        self.get_logger().info(f"to destination tote drop site pose of ({destination_drop_pose['x']:.3f}, "
                f"{destination_drop_pose['y']:.3f}, {destination_drop_pose['z']:.3f})")

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_original_complete_bin_to_tote_move_script(
                                                                    source_pick_pose,
                                                                    destination_drop_pose,
                                                                    self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    # ==========================
    # service callbacks
    # ==========================
    def cb_move_from_home_to_bin_pick(self, request: MoveRobot.Request, response: MoveRobot.Response):
        self.get_logger().info(f'------ received service request /robot_arm_move_from_home_to_bin_pick'
                              f' at ({request.target_pose.pose.position.x:.3f}, '
                              f'{request.target_pose.pose.position.y:.3f}, {request.target_pose.pose.position.z:.3f})')

         # source pose -where to get item from (bin)
        source_pick_pose = self._pose_from_req(request)
         # Perform safety check on port (bin) X,Y,Z coordinates so we don't hit the bin walls
        if not self.safety_check_pio_port_coords(source_pick_pose['x'], source_pick_pose['y'], source_pick_pose['z']):
            response.success, response.message = False, 'target pose failed safety bounds'
            self.get_logger().warn(response.message)
            return response

        self.get_logger().info(f"Moving from home to pick in bin from source pose of ("
                f"{source_pick_pose['x']:.3f}, {source_pick_pose['y']:.3f}, {source_pick_pose['z']:.3f})")

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_move_from_home_to_bin_pick_script(
                                                                    source_pick_pose,
                                                                    self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    def cb_move_from_bin_thru_home_to_tote(self, request: MoveRobot.Request, response: MoveRobot.Response):
        self.get_logger().info(f'------ received service request /robot_arm_move_from_bin_thru_home_to_tote'
                              f' at ({request.target_pose.pose.position.x:.3f}, '
                              f'{request.target_pose.pose.position.y:.3f}, {request.target_pose.pose.position.z:.3f})')

        # destination (drop-off) pose (tote)
        #TODO -get from service request in future version
        destination_drop_pose = {
            'x': self.config['destination_tote_pose']['x'],
            'y': self.config['destination_tote_pose']['y'],
            'z': self.config['destination_tote_pose']['z'],
            'rx': self.config.get('default_orientation', {}).get('rx', -3.14159),
            'ry': self.config.get('default_orientation', {}).get('ry', -0.265),
            'rz': self.config.get('default_orientation', {}).get('rz', 0.0)
        }
        # Perform safety check on dest (tote) X,Y,Z coordinates so we don't hit anything
        if not self.safety_check_dest_tote_coords(destination_drop_pose['x'], destination_drop_pose['y'], destination_drop_pose['z']):
            response.success, response.message = False, 'dest dropoff (tote) pose failed safety bounds'
            self.get_logger().warn(response.message)
            return response

        self.get_logger().info(f"Moving from item inside bin to destination tote drop site pose of ("
                f"{destination_drop_pose['x']:.3f}, {destination_drop_pose['y']:.3f}, {destination_drop_pose['z']:.3f})")

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_move_from_bin_thru_home_to_tote_script(
                                                                    destination_drop_pose,
                                                                    self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    def cb_move_from_tote_thru_home_to_repick_from_bin(self, request: MoveRobot.Request, response: MoveRobot.Response):
        self.get_logger().info(f'------ received service request /robot_arm_move_from_tote_thru_home_to_pick_from_bin'
                              f' at ({request.target_pose.pose.position.x:.3f}, '
                              f'{request.target_pose.pose.position.y:.3f}, {request.target_pose.pose.position.z:.3f})')

        # source pose -where to get item from (bin)
        source_pick_pose = self._pose_from_req(request)
        # Perform safety check on port (bin) X,Y,Z coordinates so we don't hit the bin walls
        if not self.safety_check_pio_port_coords(source_pick_pose['x'], source_pick_pose['y'], source_pick_pose['z']):
            response.success, response.message = False, 'source (bin pick) pose failed safety bounds'
            self.get_logger().warn(response.message)
            return response

        self.get_logger().info(f"Moving from tote through home into bin to pick source pose of ({source_pick_pose['x']:.3f}, "
                f"{source_pick_pose['y']:.3f}, {source_pick_pose['z']:.3f})")

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_move_from_tote_thru_home_to_repick_from_binscript(
                                                                    source_pick_pose,
                                                                    self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    # -pose required -later for induction
    def cb_robot_arm_move_from_home_to_tote(self, request: MoveRobot.Request, response: MoveRobot.Response):
        self.get_logger().info(f'------ received service request /robot_arm_move_from_home_to_tote'
                              f' at ({request.target_pose.pose.position.x:.3f}, '
                              f'{request.target_pose.pose.position.y:.3f}, {request.target_pose.pose.position.z:.3f})')

        # destination pose (tote)
        #TODO -get from service request in future version
        destination_drop_pose = {
            'x': self.config['destination_tote_pose']['x'],
            'y': self.config['destination_tote_pose']['y'],
            'z': self.config['destination_tote_pose']['z'],
            'rx': self.config.get('default_orientation', {}).get('rx', -3.14159),
            'ry': self.config.get('default_orientation', {}).get('ry', -0.265),
            'rz': self.config.get('default_orientation', {}).get('rz', 0.0)
        }
        # Perform safety check on dest (tote) X,Y,Z coordinates so we don't hit anything
        if not self.safety_check_dest_tote_coords(destination_drop_pose['x'], destination_drop_pose['y'], destination_drop_pose['z']):
            response.success, response.message = False, 'dest tote pose failed safety bounds'
            self.get_logger().warn(response.message)
            return response

        self.get_logger().info(f"Moving from home to destination tote site pose of ("
                f"{destination_drop_pose['x']:.3f}, {destination_drop_pose['y']:.3f}, {destination_drop_pose['z']:.3f})")

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_move_from_home_to_tote_script(
                                                                    destination_drop_pose,
                                                                    self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response



    # ---------------------------------- Trigger services ------------------------------------
    # -no pose -just use 'Trigger' (service type provided in the std_srvs package. has empty request, returns bool success + message)
    def cb_drop_item(self, request: Trigger.Request, response: Trigger.Response):
        self.get_logger().info('------ received service request /robot_arm_drop_item')

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_drop_item_script(self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    def cb_drop_item_into_autobagger(self, request: Trigger.Request, response: Trigger.Response):
        self.get_logger().info('------ received service request /robot_arm_drop_item_into_autobagger')

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_drop_item_into_autobagger_script(self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    def cb_move_from_tote_to_home_position(self, request: Trigger.Request, response: Trigger.Response):
        self.get_logger().info('------ received service request /robot_arm_move_from_tote_to_home_position')
        #Moving from dropoff position to home position

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_move_from_tote_to_home_position_script(self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    def cb_move_from_bin_to_home_position(self, request: Trigger.Request, response: Trigger.Response):
        self.get_logger().info('------ received service request /robot_arm_move_from_bin_to_home_position')
        #Moving from inside bin to home position -typically after a failed pick to take another picture and detection

        # actually generate movement script using controller
        script = cypick.robot_urscript_generator.generate_robot_arm_move_from_bin_to_home_position_script(self.config)

        #send script to robot over socket
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    def cb_cycle_autobagger(self, request: Trigger.Request, response: Trigger.Response):
        self.get_logger().info('------ received service request /robot_arm_cycle_autobagger')

        script = cypick.robot_urscript_generator.generate_robot_arm_cycle_autobagger_script(self.config)

        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response


    def cb_jog_relative(self, request: MoveRobot.Request, response: MoveRobot.Response):
        """Jog to an absolute target pose with no safety checks. For pendant/UI use."""
        pose = self._pose_from_req(request)
        self.get_logger().info(f'------ received service request /robot_jog_relative'
                              f' to ({pose["x"]:.3f}, {pose["y"]:.3f}, {pose["z"]:.3f})')

        script = cypick.robot_urscript_generator.generate_robot_jog_relative_script(pose, self.config)
        response.success, response.message = self._send_script(script)
        self.get_logger().info(f"  {response.message}")
        return response

    def cb_suction_on(self, request: Trigger.Request, response: Trigger.Response):
        self.get_logger().info('------ suction ON')
        vac_pin = self.config.get('vacuum_output', 4)
        script = f'def suction_on():\n  set_digital_out({vac_pin}, True)\nend\n'
        response.success, response.message = self._send_script(script)
        return response

    def cb_suction_off(self, request: Trigger.Request, response: Trigger.Response):
        self.get_logger().info('------ suction OFF')
        vac_pin = self.config.get('vacuum_output', 4)
        script = f'def suction_off():\n  set_digital_out({vac_pin}, False)\nend\n'
        response.success, response.message = self._send_script(script)
        return response

    # ==========================
    # Shutdown
    # ==========================

    def destroy_node(self):
        """Clean up socket"""
        self.get_logger().info('Cleaning up URScript socket...')
        try:
            if hasattr(self, 'urscript_socket') and self.urscript_socket is not None:
                self.urscript_socket.close()
                self.get_logger().info('URScript socket closed')
        except Exception as e:
            self.get_logger().warn(f'Error during cleanup: {str(e)}')
        super().destroy_node()


def main(args=None):
    from cypick.singleton import acquire_lock
    acquire_lock('robot_server')
    rclpy.init(args=args)
    node = RobotServerNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()

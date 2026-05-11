#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from rclpy.time import Time
from std_msgs.msg import Bool
from geometry_msgs.msg import PoseStamped, TransformStamped
from sensor_msgs.msg import JointState
from cypick_msgs.msg import GripQuality

from rtde_receive import RTDEReceiveInterface
import tf2_ros
import math
import os
import yaml
from ament_index_python.packages import get_package_share_directory

def rvec_to_quat(rx: float, ry: float, rz: float):
    """Convert UR axis-angle (Rodrigues) vector to quaternion (x,y,z,w)."""
    angle = math.sqrt(rx*rx + ry*ry + rz*rz)
    if angle < 1e-12:
        return (0.0, 0.0, 0.0, 1.0)
    ax = rx / angle
    ay = ry / angle
    az = rz / angle
    s = math.sin(angle / 2.0)
    return (ax * s, ay * s, az * s, math.cos(angle / 2.0))

class URIOMonitor(Node):
    # Fallback defaults (used only if config key is missing)
    _DEFAULT_ROBOT_IP = '192.168.203.105'
    _DEFAULT_POLL_RATE_HZ = 10.0

    def __init__(self):
        super().__init__('system_monitor')
        from cypick.version import log_version_banner
        log_version_banner(self)

        # Load unified system config
        config_file_path = os.path.join(
            get_package_share_directory('cypick'), 'config', 'system_config.yaml')
        try:
            with open(config_file_path, 'r') as f:
                full_config = yaml.safe_load(f)
        except Exception as e:
            self.get_logger().warn(f'Could not load system_config.yaml: {e}, using defaults')
            full_config = {}

        net_cfg = full_config.get('network', {})
        io_cfg = full_config.get('io_pins', {})
        frames_cfg = full_config.get('frames', {})
        sm_cfg = full_config.get('system_monitor', {})

        # I/O pin assignments from config
        self.BIN_PROXIMITY_PLC_INPUT_NUM = io_cfg.get('bin_proximity_input', 4)
        self.TOTE_PRESENT_PLC_INPUT_NUM = io_cfg.get('tote_present_input', 0)
        self.AUTOBAGGER_CONNECTED_PLC_INPUT_NUM = io_cfg.get('autobagger_connected_input', 2)
        self.BIN_VACUUM_SWITCH_OUT1_END_EFF_TOOL_INPUT_NUM = io_cfg.get('vacuum_switch_out1_tool_input', 16)
        self.BIN_VACUUM_SWITCH_OUT2_END_EFF_TOOL_INPUT_NUM = io_cfg.get('vacuum_switch_out2_tool_input', 17)
        self.VACUUM_ON_PLC_DIGITAL_OUTPUT_NUM = io_cfg.get('vacuum_output', 4)
        self.ROBOT_MOVING_PLC_RTDE_INTEGER_REG_NUM = io_cfg.get('robot_moving_rtde_register', 12)
        self.ROBOT_IN_OR_OVER_BIN_PLC_INPUT_NUM = io_cfg.get('robot_in_or_over_bin_rtde_register', 13)

        self.ROBOT_IP = net_cfg.get('robot_ip', self._DEFAULT_ROBOT_IP)
        self.POLL_RATE_HZ = sm_cfg.get('poll_rate_hz', self._DEFAULT_POLL_RATE_HZ)

        # ---- Parameters (so you can remap frames without code edits) ----
        default_base_frame = frames_cfg.get('base_frame', 'base_link')
        default_tool_frame = frames_cfg.get('tool_frame', 'tool0')
        default_joint_names = sm_cfg.get('joint_names',
            ['shoulder_pan_joint', 'shoulder_lift_joint', 'elbow_joint',
             'wrist_1_joint', 'wrist_2_joint', 'wrist_3_joint'])

        self.declare_parameter('base_frame', default_base_frame)
        self.declare_parameter('tool_frame', default_tool_frame)
        self.declare_parameter('joint_names', default_joint_names)
        self.base_frame = self.get_parameter('base_frame').get_parameter_value().string_value
        self.tool_frame = self.get_parameter('tool_frame').get_parameter_value().string_value
        self.joint_names = [n for n in self.get_parameter('joint_names').get_parameter_value().string_array_value]

        # Connection state
        self.is_connected = False
        self.last_is_connected = False
        self.rtde_r = None
        self.reconnect_attempts = 0

        # Initialize publishers
        # bin_present is published by opta_bin_present_node (Arduino Opta hardware sensor)
        self.tote_present_pub = self.create_publisher(Bool, '/tote_present', 10)
        self.vacuum_on_pub = self.create_publisher(Bool, '/vacuum_on', 10)
        # converted to Bool from int registers 12,13
        self.robot_moving_pub = self.create_publisher(Bool, '/robot_moving', 10)
        self.robot_in_or_over_bin_pub = self.create_publisher(Bool, '/robot_in_or_over_bin', 10)
        self.suction_grasp_quality_pub = self.create_publisher(GripQuality, '/suction_grasp_quality', 10)
        # New publisher for connection health
        self.system_monitor_connected_pub = self.create_publisher(Bool, '/system_monitor_connected', 10)
        # Publisher for robot readiness
        self.robot_ready_pub = self.create_publisher(Bool, '/robot_ready', 10)
        # Publisher for autobagger connected (DI2)
        self.autobagger_connected_pub = self.create_publisher(Bool, '/autobagger_connected', 10)

        # ---- New publishers (pose & joints) ----
        self.tcp_pose_pub = self.create_publisher(PoseStamped, '/robot_tcp_pose', 10)
        self.joint_state_pub = self.create_publisher(JointState, '/joint_states', 10)
        self.tf_broadcaster = tf2_ros.TransformBroadcaster(self)

        self.last_mode_str = ""

        # Attempt initial connection (non-blocking)
        self.attempt_connect()

        # Create timer
        self.timer = self.create_timer(1.0 / self.POLL_RATE_HZ, self.poll_states_callback)
        self.get_logger().info(f'URIOMonitor polling at {self.POLL_RATE_HZ} Hz')


    def attempt_connect(self):
        """Single non-blocking connection attempt"""
        try:
            self.get_logger().info(f'Attempting to connect to robot at {self.ROBOT_IP}...')
            
            # Clean up any existing connection
            if self.rtde_r is not None:
                try:
                    self.rtde_r.disconnect()
                except Exception:
                    pass
                self.rtde_r = None

            # Attempt new connection
            self.rtde_r = RTDEReceiveInterface(self.ROBOT_IP)

            # Actually verify the connection works
            if self.rtde_r.isConnected():
                # Do a test read to ensure it's really working
                try:
                    _ = self.rtde_r.getDigitalInState(0)  # test read
                    self.is_connected = True
                    self.reconnect_attempts = 0
                    self.get_logger().info('Successfully connected to robot via RTDE')
                except Exception as e:
                    self.get_logger().warn(f'RTDE interface created but test read failed: {e}')
                    self.is_connected = False
                    self.rtde_r.disconnect()
                    self.rtde_r = None
            else:
                self.get_logger().warn('RTDE interface created but isConnected() returned False')
                self.is_connected = False
                if self.rtde_r:
                    self.rtde_r.disconnect()
                    self.rtde_r = None

        except Exception as e:
            self.get_logger().error(f'Connection to robot failed: {e}')
            self.is_connected = False
            self.rtde_r = None


    def is_robot_ready_for_program(self):
        """Check if robot is in a state to receive and execute programs"""
        if not self.is_connected or self.rtde_r is None:
            return False

        try:
            robot_mode_num = self.rtde_r.getRobotMode()
            robot_mode_names = {
                -1: "DISCONNECTED",
                0: "CONFIRM_SAFETY",
                1: "BOOTING",
                2: "POWER_OFF",
                3: "POWER_ON",
                4: "IDLE",
                5: "BACKDRIVE",
                6: "RUNNING",
                7: "UPDATING_FIRMWARE"
            }
            robot_mode_str = f'robot_mode={robot_mode_num} ({robot_mode_names.get(robot_mode_num, "UNKNOWN")})'

            safety_mode_num = self.rtde_r.getSafetyMode()
            safety_mode_names = {
                1: "NORMAL",
                2: "REDUCED",
                3: "PROTECTIVE_STOP",
                4: "RECOVERY",
                5: "SAFEGUARD_STOP",
                6: "SYSTEM_EMERGENCY_STOP",
                7: "ROBOT_EMERGENCY_STOP",
                8: "VIOLATION",
                9: "FAULT"
            }
            safety_mode_str = f'safety_mode={safety_mode_num} ({safety_mode_names.get(safety_mode_num, "UNKNOWN")})'

            mode_str = robot_mode_str + ', ' + safety_mode_str
            if(mode_str != self.last_mode_str):
                self.get_logger().info('Robot mode changed: ' + mode_str)
            self.last_mode_str = mode_str
            
            # Robot modes:
            # -1: DISCONNECTED
            # 0: CONFIRM_SAFETY
            # 1: BOOTING
            # 2: POWER_OFF
            # 3: POWER_ON
            # 4: IDLE
            # 5: BACKDRIVE
            # 6: RUNNING
            # 7: UPDATING_FIRMWARE
            
            # Robot should be in one of these modes to accept programs
            acceptable_modes = [6, 7]  # RUNNING, or mode 7
            
            # Safety mode should be normal (1)
            # 1: NORMAL
            # 2: REDUCED
            # 3: PROTECTIVE_STOP
            # 4: RECOVERY
            # 5: SAFEGUARD_STOP
            # 6: SYSTEM_EMERGENCY_STOP
            # 7: ROBOT_EMERGENCY_STOP
            # 8: VIOLATION
            # 9: FAULT
            
            if robot_mode_num in acceptable_modes and safety_mode_num == 1:
                return True
            else:
                # Only log occasionally to avoid spam (once every 2 seconds at 10Hz)
                if self.reconnect_attempts % 20 == 0:
                    self.get_logger().debug(f'Robot not ready: mode={robot_mode_num}, safety={safety_mode_num}')
                return False
                
        except Exception as e:
            self.get_logger().error(f'Error checking robot readiness: {e}')
            return False

    def publish_tcp_pose_and_tf(self, now: Time):
        """Publish /robot_tcp_pose and a TF for base->tool."""
        try:
            tcp = self.rtde_r.getActualTCPPose()  # [x,y,z, rx,ry,rz] (meters, radians)
            x, y, z, rx, ry, rz = tcp
            qx, qy, qz, qw = rvec_to_quat(rx, ry, rz)

            # PoseStamped
            pose_msg = PoseStamped()
            pose_msg.header.stamp = now.to_msg()
            pose_msg.header.frame_id = self.base_frame
            pose_msg.pose.position.x = float(x)
            pose_msg.pose.position.y = float(y)
            pose_msg.pose.position.z = float(z)
            pose_msg.pose.orientation.x = qx
            pose_msg.pose.orientation.y = qy
            pose_msg.pose.orientation.z = qz
            pose_msg.pose.orientation.w = qw
            self.tcp_pose_pub.publish(pose_msg)

            # TF
            t = TransformStamped()
            t.header.stamp = now.to_msg()
            t.header.frame_id = self.base_frame
            t.child_frame_id = self.tool_frame
            t.transform.translation.x = float(x)
            t.transform.translation.y = float(y)
            t.transform.translation.z = float(z)
            t.transform.rotation.x = qx
            t.transform.rotation.y = qy
            t.transform.rotation.z = qz
            t.transform.rotation.w = qw
            self.tf_broadcaster.sendTransform(t)

        except Exception as e:
            self.get_logger().error(f'Error publishing TCP pose/TF: {e}')

    def publish_joint_states(self, now: Time):
        """Publish /joint_states from getActualQ()."""
        try:
            q = self.rtde_r.getActualQ()  # 6 joint positions (radians)
            msg = JointState()
            msg.header.stamp = now.to_msg()
            # If configured joint_names length mismatches, fall back to empty names
            if len(self.joint_names) == len(q):
                msg.name = list(self.joint_names)
            msg.position = list(map(float, q))
            self.joint_state_pub.publish(msg)
        except Exception as e:
            self.get_logger().error(f'Error publishing joint states: {e}')

    def poll_states_callback(self):
        """Poll robot states and publish to ROS topics"""
        try:
            # Check connection status
            if self.rtde_r is not None:
                self.is_connected = self.rtde_r.isConnected()
            else:
                self.is_connected = False

            # Log connection state changes
            if self.is_connected and not self.last_is_connected:
                self.get_logger().info("RTDE Receive Interface is connected")
            elif not self.is_connected and self.last_is_connected:
                self.get_logger().warn("RTDE Receive Interface is NOT connected")
            self.last_is_connected = self.is_connected

            # Timestamp for this cycle
            now = self.get_clock().now()

            if self.is_connected:
                try:
                    # --- IO/state reads ---
                    tote_present = self.rtde_r.getDigitalInState(self.TOTE_PRESENT_PLC_INPUT_NUM)
                    vacuum_on = bool(self.rtde_r.getDigitalOutState(self.VACUUM_ON_PLC_DIGITAL_OUTPUT_NUM))
                    #-before Nov 4/2025 using PLC inputs and long wire for Schmalz vacuum switch quality 2 input bits
                    #vac1 = self.rtde_r.getDigitalInState(self.BIN_VACUUM_SWITCH_OUT1_PLC_INPUT_NUM)
                    #vac2 = self.rtde_r.getDigitalInState(self.BIN_VACUUM_SWITCH_OUT2_PLC_INPUT_NUM)
                    #-starting Nov 4/2025 using tool end input instead of PLC inputs for Schmalz vacuum switch quality 2 input bits
                    tool_inputs = self.rtde_r.getActualDigitalInputBits()  # Get all tool digital inputs as bits
                    vac1 = bool(tool_inputs & (1 << self.BIN_VACUUM_SWITCH_OUT1_END_EFF_TOOL_INPUT_NUM))
                    vac2 = bool(tool_inputs & (1 << self.BIN_VACUUM_SWITCH_OUT2_END_EFF_TOOL_INPUT_NUM))
                    #print(f'Tool Inputs: {tool_inputs}  vac1: {vac1}  vac2: {vac2}')
                    robot_moving = bool(self.rtde_r.getOutputIntRegister(self.ROBOT_MOVING_PLC_RTDE_INTEGER_REG_NUM))
                    robot_in_or_over_bin = bool(self.rtde_r.getOutputIntRegister(self.ROBOT_IN_OR_OVER_BIN_PLC_INPUT_NUM))

                    # Publish IO/state topics
                    self.tote_present_pub.publish(Bool(data=True))  # tote gating disabled
                    self.vacuum_on_pub.publish(Bool(data=vacuum_on))
                    self.robot_moving_pub.publish(Bool(data=robot_moving))
                    self.robot_in_or_over_bin_pub.publish(Bool(data=robot_in_or_over_bin))

                    # Publish grip quality
                    msg = GripQuality()
                    if vac1:    #higher threshold to trip Schmalz OUT1
                        msg.quality = GripQuality.GOOD_GRIP      #uint8 GOOD_GRIP = 3
                    elif vac2:   #lower threshold to trip Schmalz OUT2  (but tripping OUT2 still means holding something)
                        msg.quality = GripQuality.PARTIAL_GRIP   #uint8 PARTIAL_GRIP = 1
                    else:
                        msg.quality = GripQuality.NO_GRIP        #uint8 NO_GRIP = 0
                    self.suction_grasp_quality_pub.publish(msg)

                    # Robot readiness
                    robot_ready = self.is_robot_ready_for_program()
                    self.robot_ready_pub.publish(Bool(data=robot_ready))

                    # Autobagger connected (DI2)
                    autobagger_connected = self.rtde_r.getDigitalInState(self.AUTOBAGGER_CONNECTED_PLC_INPUT_NUM)
                    self.autobagger_connected_pub.publish(Bool(data=bool(autobagger_connected)))

                    # ---- publish pose/TF and joints ----
                    self.publish_tcp_pose_and_tf(now)
                    self.publish_joint_states(now)

                except Exception as e:
                    self.get_logger().error(f'Error polling robot states: {e}')
                    self.is_connected = False
                    # Publish not ready when error
                    self.robot_ready_pub.publish(Bool(data=False))
                    self.autobagger_connected_pub.publish(Bool(data=False))

            else:
                # We're disconnected, attempt to reconnect (with backoff)
                self.reconnect_attempts += 1
                # Only try reconnecting every 20 polls (2 seconds at 10Hz) to avoid spam
                if self.reconnect_attempts % 20 == 1:
                    self.attempt_connect()
                # Publish not ready when disconnected
                self.robot_ready_pub.publish(Bool(data=False))
                self.autobagger_connected_pub.publish(Bool(data=False))

        except Exception as e:
            self.get_logger().error(f'Error in poll_states_callback: {e}')
            self.is_connected = False
            self.robot_ready_pub.publish(Bool(data=False))
            self.autobagger_connected_pub.publish(Bool(data=False))

        finally:
            # Always publish connection state every cycle
            self.system_monitor_connected_pub.publish(Bool(data=self.is_connected))


    def destroy_node(self):
        try:
            if hasattr(self, 'rtde_r') and self.rtde_r is not None:
                self.rtde_r.disconnect()
                self.get_logger().info('RTDE disconnected')
        except Exception as e:
            self.get_logger().warn(f'RTDE disconnect error: {e}')
        super().destroy_node()


def main(args=None):
    from cypick.singleton import acquire_lock
    acquire_lock('system_monitor')
    rclpy.init(args=args)
    try:
        node = URIOMonitor()
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        if 'node' in locals():
            node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
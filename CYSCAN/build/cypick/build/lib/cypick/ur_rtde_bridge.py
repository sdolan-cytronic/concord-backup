#!/usr/bin/env python3
import time
import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32

# pip install ur-rtde
from rtde_control import RTDEControlInterface
from rtde_receive import RTDEReceiveInterface

class URRTDEBridge(Node):
    def __init__(self):
        super().__init__('ur_rtde_bridge')
        from cypick.version import log_version_banner
        log_version_banner(self)

        # Load config for defaults
        import os, yaml
        from ament_index_python.packages import get_package_share_directory
        default_ip = '192.168.203.105'
        default_poll_hz = 20.0
        default_state_reg = 12
        try:
            cfg_path = os.path.join(get_package_share_directory('cypick'), 'config', 'system_config.yaml')
            with open(cfg_path, 'r') as f:
                full_config = yaml.safe_load(f)
            default_ip = full_config.get('network', {}).get('robot_ip', default_ip)
            rtde_cfg = full_config.get('ur_rtde_bridge', {})
            default_poll_hz = rtde_cfg.get('poll_hz', default_poll_hz)
            default_state_reg = rtde_cfg.get('state_register', default_state_reg)
        except Exception:
            pass

        # Params
        self.declare_parameter('robot_ip', default_ip)
        self.declare_parameter('poll_hz', default_poll_hz)
        self.robot_ip = self.get_parameter('robot_ip').get_parameter_value().string_value
        self.poll_hz = float(self.get_parameter('poll_hz').get_parameter_value().double_value)
        self.state_register = default_state_reg

        # RTDE control/receive
        self.get_logger().info(f'Connecting to UR RTDE at {self.robot_ip} ...')
        self.rtde_r = RTDEReceiveInterface(self.robot_ip)   # read robot->ROS registers
        self.rtde_c = RTDEControlInterface(self.robot_ip)   # write ROS->robot registers
        self.rtde_c.setInputIntRegister(self.state_register, 0)
        self.get_logger().info('RTDE connected')

        # Publishers/Subscribers
        self.state_pub = self.create_publisher(Int32, 'ur_program_state_code', 10)
        self.cmd_sub   = self.create_subscription(Int32, 'ur_command_code', self._cmd_cb, 10)

        # Timer to poll output register 0
        period = 1.0 / self.poll_hz if self.poll_hz > 0 else 0.05
        self.last_code = None
        self.timer = self.create_timer(period, self._poll_state)

    # Robot -> ROS: read output int register 12
    def _poll_state(self):
        try:
            code = self.rtde_r.getOutputIntRegister(self.state_register)  # integer
            self.state_pub.publish(Int32(data=int(code)))
        except Exception as e:
            self.get_logger().warn(f'RTDE read failed: {e}')

    # ROS -> Robot: write input int register 0
    def _cmd_cb(self, msg: Int32):
        try:
            self.rtde_c.setInputIntRegister(self.state_register, int(msg.data))
            # (Optional) flush by tiny sleep; some users prefer explicit pacing
            time.sleep(0.001)
        except Exception as e:
            self.get_logger().error(f'RTDE write failed: {e}')

def main():
    from cypick.singleton import acquire_lock
    acquire_lock('ur_rtde_bridge')
    rclpy.init()
    node = URRTDEBridge()
    try:
        rclpy.spin(node)
    finally:
        try:
            node.rtde_c.stopScript()  # no-op if not running External Control
        except Exception:
            pass
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()

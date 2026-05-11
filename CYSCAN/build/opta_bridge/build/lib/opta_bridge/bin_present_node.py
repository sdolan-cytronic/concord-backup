#!/usr/bin/env python3
import subprocess
import threading
import rclpy
from rclpy.node import Node
from std_msgs.msg import Bool


class BinPresentNode(Node):
    def __init__(self):
        super().__init__('opta_bin_present_node')
        self.declare_parameter('port', '/dev/arduino_opta')
        self.declare_parameter('baud', 115200)

        self.port = self.get_parameter('port').value
        self.baud = self.get_parameter('baud').value

        self.pub = self.create_publisher(Bool, 'bin_present', 10)
        self.latest = None
        self.lock = threading.Lock()

        self.reader = threading.Thread(target=self._read_loop, daemon=True)
        self.reader.start()
        self.timer = self.create_timer(0.1, self.tick)

    def _read_loop(self):
        while rclpy.ok():
            try:
                subprocess.run(
                    ['stty', '-F', self.port, str(self.baud), 'raw', '-echo', '-hupcl'],
                    check=True, capture_output=True,
                )
                self.get_logger().info(f'Connected to {self.port}')
                with open(self.port, 'rb', buffering=0) as f:
                    while rclpy.ok():
                        line = f.readline().strip()
                        if line in (b'0', b'1'):
                            with self.lock:
                                self.latest = line == b'1'
            except OSError as e:
                self.get_logger().warn(f'Serial error: {e}, retrying...')
                import time
                time.sleep(2)

    def tick(self):
        with self.lock:
            val = self.latest
        if val is not None:
            msg = Bool()
            msg.data = val
            self.pub.publish(msg)


def main(args=None):
    rclpy.init(args=args)
    node = BinPresentNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()

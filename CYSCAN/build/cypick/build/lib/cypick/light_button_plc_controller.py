#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from std_srvs.srv import SetBool



class LightButtonPLCController(Node):
    def __init__(self):
        super().__init__('light_button_plc_controller')
        from cypick.version import log_version_banner
        log_version_banner(self)
        self.get_logger().info('light/button controller starting up...')

        self.create_service(SetBool, 'set_white_light', self.set_white_light_callback)
        self.get_logger().info('-listening for service calls to /set_white_light')

        self.create_service(SetBool, 'set_red_light', self.set_red_light_callback)
        self.get_logger().info('-listening for service calls to /set_red_light')

        self.create_service(SetBool, 'set_green_light', self.set_green_light_callback)
        self.get_logger().info('-listening for service calls to /set_green_light')



    def set_white_light_callback(self, request, response):
        """Service callback for controlling the white light"""
        self.get_logger().info(f'White light service called with {request.data}')
        response.success = True
        response.message = f'White light set to {request.data}'
        self.get_logger().info(f'srv response: success={response.success}, message={response.message}')
        return response
    
    def set_red_light_callback(self, request, response):
        """Service callback for controlling the red light"""
        self.get_logger().info(f'Red light service called with {request.data}')
        response.success = True
        response.message = f'Red light set to {request.data}'
        self.get_logger().info(f'srv returning: success={response.success}, message={response.message}')
        return response

    def set_green_light_callback(self, request, response):
        """Service callback for controlling the green light"""
        self.get_logger().info(f'Green light service called with {request.data}')
        response.success = True
        response.message = f'Green light set to {request.data}'
        self.get_logger().info(f'srv returning: success={response.success}, message={response.message}')
        return response
    

def main(args=None):
    from cypick.singleton import acquire_lock
    acquire_lock('light_button_plc_controller')
    rclpy.init(args=args)
    light_button_node = LightButtonPLCController()
    try:
        rclpy.spin(light_button_node)
    except KeyboardInterrupt:
        pass
    light_button_node.destroy_node()
    rclpy.shutdown()    


if __name__ == '__main__':
    main()        


#!/usr/bin/env python3

from flask import request
import rclpy
from rclpy.node import Node
import logging
from std_msgs.msg import Bool, String, Int32
from geometry_msgs.msg import PoseStamped
from cypick_msgs.srv import LineItem
from cypick_msgs.msg import GripQuality
from std_srvs.srv import Trigger, SetBool
from cypick_msgs.srv import MoveRobot
from cypick_msgs.srv import BestPick
from typing import Optional
import time
import json
import base64
from datetime import datetime
import os
from ament_index_python.packages import get_package_share_directory
import yaml
import socket

class LineItemServer(Node):
    """Provides a ROS2 service that accepts SKU, quantity, and label data
    to perform picking operations for an individual line item in an order.
    """
    # state machine states
    STATE_ROBOT_OFFLINE = 0
    STATE_DORMANT = 1   #wait for both API call and bin to be present
    STATE_HAVE_BIN_AND_API_CALL_WAITING_FOR_DEST_TOTE_OR_AUTOBAGGER = 3
    #launch sequence of 'quantity' picks in line_item
    STATE_START_FIRST_PICK_IN_ORDER = 4
    STATE_LAUNCH_FIRST_VISION_DETECTION_AND_SELECTION = 5
    STATE_FIRST_GO_PICK_IN_BIN = 6
    #STATE_WAIT_FOR_ITEM_SELECTION = 7
    #STATE_AUTOBAGGER_WAIT_FOR_WAITING_FOR_LABEL = 8
    #STATE_AUTOBAGGER_WAIT_FOR_LABEL_PRINT_CONF = 9
    #STATE_AUTOBAGGER_WAIT_FOR_BAG_OPEN = 10
    STATE_WAIT_FOR_FIRST_PICK_ROBOT_NOT_MOVING = 11
    STATE_WAIT_FOR_PICK_ACTION_ROBOT_TO_BE_MOVING = 12
    STATE_WAIT_FOR_PICK_ROBOT_ACTION_FINISHED_STOP_MOVING = 13
    STATE_WAIT_FOR_GOOD_PICK_VACUUM_GRIP = 14
    STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_PICK = 15
    STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING = 16
    STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_STOP_MOVING = 17
    STATE_WAIT_FOR_MOVE_TO_TOTE_ROBOT_TO_BE_MOVING = 18
    STATE_WAIT_FOR_ROBOT_TO_STOP_AT_TOTE_DROPOFF_POINT = 19
    STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_SUCCESSFUL_DROPOFF = 20
    STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_DELIVERY_TO_TOTE = 21
    STATE_WAIT_FOR_FULL_RELEASE = 22
    STATE_LINE_ITEM_COMPLETE = 23
    STATE_LINE_ITEM_COMPLETE_WAIT_ROBOT_TO_ARRIVE_HOME = 24
    STATE_START_NEXT_INDIVIDUAL_PICK_IN_ORDER = 25
    STATE_LAUNCH_SECONDARY_VISION_DETECTION_AND_SELECTION = 26
    STATE_WAIT_FOR_SECONDARY_PICK_ROBOT_NOT_MOVING = 27
    STATE_SECONDARY_GO_PICK_IN_BIN = 28
    STATE_WAIT_FOR_BIN_TO_LEAVE = 29
    STATE_TEMP_ENDLESS_LOOP = 30
    STATE_AUTOBAGGER_CYCLE = 31
    STATE_WAIT_FOR_AUTOBAGGER_CYCLE_MOVING = 32
    STATE_WAIT_FOR_AUTOBAGGER_CYCLE_COMPLETE = 33

    # Fallback defaults (used only if config key is missing)
    _DEFAULT_STATE_MACHINE_RATE_HZ = 10.0
    _DEFAULT_ONLINE_TIMEOUT_SECS = 2
    _DEFAULT_BIN_TIMEOUT_SECS = 1
    _DEFAULT_LINE_ITEM_TIMEOUT_SECS = 30
    _DEFAULT_TOTE_TIMEOUT_SECS = 1
    _DEFAULT_ROBOT_MSG_TIMEOUT_SECS = 2

    def __init__(self):
        super().__init__('line_item_server')
        from cypick.version import log_version_banner
        log_version_banner(self)

        # create service for 'api_node' to call us
        self.srv = self.create_service(LineItem, '/line_item', self.ros_service_line_item_callback)
        self.get_logger().info('ROS2 service server is listening on /line_item')

        now = time.monotonic()

        # -system state topics   -make sure system_monitor, robot script transmitter socket and robot is ready to be online
        #/system_monitor_connected
        self.create_subscription(Bool, '/system_monitor_connected', self.system_monitor_connected_callback, 10)
        self.system_monitor_connected = False
        self.system_monitor_connected_rec_secs = now
        #/robot_ready
        self.create_subscription(Bool, '/robot_ready', self.robot_ready_callback, 10)
        self.robot_ready = False
        self.robot_ready_rec_secs = now
        #/robot_ok_for_command
        self.create_subscription(Bool, '/robot_ok_for_command', self.robot_ok_for_command_callback, 10)
        self.robot_ok_for_command = False
        self.robot_ok_for_command_rec_secs = now

        #/bin_present
        self.create_subscription(Bool, '/bin_present', self.bin_present_callback, 10)
        self.bin_present = False
        self.bin_present_time_rec_secs = now
        self.last_bin_present=False
        #/tote_present
        self.create_subscription(Bool, '/tote_present', self.tote_present_callback, 10)
        self.tote_present = True  # tote gating disabled
        self.tote_present_time_rec_secs = now
        self.last_tote_3ago=False
        self.last_tote_2ago=False
        self.last_tote_1ago=False
        #tote yank alarm
        self.line_item_tote_error=False
        self.tote_removed_error_flashing = False
        self.tote_removed_error_flashing_counter=0        
        # -is tote owned by robot?
        self.tote_owned_by_robot = False
        #/barcode
        #self.create_subscription(String, '/barcode', self.barcode_callback, 10)
        #self.last_barcode_scanned = ''
        self.tote_barcode = 'barcode_123'
        #/vacuum_on
        self.create_subscription(Bool, '/vacuum_on', self.vacuum_on_callback, 10)
        self.vacuum_on = False
        #/suction_grasp_quality
        self.create_subscription(GripQuality, '/suction_grasp_quality', self.suction_grasp_quality_callback, 10)
        self.suction_grasp_quality = GripQuality.NO_GRIP
         # --robot operation topics--
         #/robot_moving
        self.create_subscription(Bool, '/robot_moving', self.robot_moving_callback, 10)
        self.robot_moving = True    #default to moving until we hear otherwise to force waiting for recent system monitor msg
        self.robot_moving_rec_secs = now
        #/robot_in_or_over_bin
        self.create_subscription(Bool, '/robot_in_or_over_bin', self.robot_in_or_over_bin_callback, 10)
        self.robot_in_or_over_bin = False
        self.robot_in_or_over_bin_rec_secs = now
        #topics to publish state machine state
        self.pub_state_machine_state = self.create_publisher(String, '/line_item_state_machine_state', 10)
        self.pub_state_machine_num = self.create_publisher(Int32, '/line_item_state_machine_num', 10)

       # robot moving ROS2 service clients hosted by 'robot_server' node
        self.move_client_home_to_bin =  self.create_client(MoveRobot, "/robot_arm_move_from_home_to_bin_pick")
        self.move_client_bin_to_tote =  self.create_client(MoveRobot, "/robot_arm_move_from_bin_thru_home_to_tote")
        self.move_client_drop_item =    self.create_client(Trigger,   "/robot_arm_drop_item")
        self.move_client_tote_to_home = self.create_client(Trigger,   "/robot_arm_move_from_tote_to_home_position")   
        self.delay_start = now

        # Load unified system config
        config_file_path = os.path.join(get_package_share_directory('cypick'), 'config', 'system_config.yaml')
        try:
            with open(config_file_path, 'r') as file:
                full_config = yaml.safe_load(file)
        except FileNotFoundError:
            raise FileNotFoundError(f"Config file not found: {config_file_path}")
        except yaml.YAMLError as exc:
            raise ValueError(f"Error parsing config file: {exc}")

        # Build flat config dict for backward compat with rest of this node
        motion_cfg = full_config.get('robot_motion', {})
        self.config = {
            'pick_suction_on_get_grip_delay_time': motion_cfg.get('pick_suction_on_get_grip_delay_time', 0.2),
            'drop_suction_off_delay_time': motion_cfg.get('drop_suction_off_delay_time', 0.1),
            'suction_sensor_enabled': motion_cfg.get('suction_sensor_enabled', True),
        }

        # Line item timing parameters from config
        li_cfg = full_config.get('line_item', {})
        self.STATE_MACHINE_RATE_HZ = li_cfg.get('state_machine_rate_hz', self._DEFAULT_STATE_MACHINE_RATE_HZ)
        self.ONLINE_TIMEOUT_SECS = li_cfg.get('online_timeout_secs', self._DEFAULT_ONLINE_TIMEOUT_SECS)
        self.BIN_TIMEOUT_SECS = li_cfg.get('bin_timeout_secs', self._DEFAULT_BIN_TIMEOUT_SECS)
        self.LINE_ITEM_TIMEOUT_SECS = li_cfg.get('line_item_timeout_secs', self._DEFAULT_LINE_ITEM_TIMEOUT_SECS)
        self.TOTE_TIMEOUT_SECS = li_cfg.get('tote_timeout_secs', self._DEFAULT_TOTE_TIMEOUT_SECS)
        self.ROBOT_MSG_TIMEOUT_SECS = li_cfg.get('robot_msg_timeout_secs', self._DEFAULT_ROBOT_MSG_TIMEOUT_SECS)

        # Network config
        net_cfg = full_config.get('network', {})
        self.wms_close_bin_url = net_cfg.get('wms_close_bin_url', 'https://api.cytronic.ai/picker/complete/')

        # Label printer config from unified config
        lp_cfg = full_config.get('label_printer', {})
        self.printer_ip = lp_cfg.get('printer_ip', None)
        self.printer_port = lp_cfg.get('printer_port', 9100)
        if self.printer_ip:
            self.get_logger().info(f"Label printer configured: {self.printer_ip}:{self.printer_port}")
        else:
            self.get_logger().warn("Label printer IP not configured")

        # Internal storage of the last line item's expected size
        self.expected_width_val = 0.0
        self.expected_length_val = 0.0
        self.units_val = ""
        self.expected_tol_pct_val = 0.0

        #turn off lights
        self.call_bool_service('/set_white_light', False)
        self.call_bool_service('/set_green_light', False)
        self.call_bool_service('/set_red_light', False)

        #clear line item and go to start state
        self.clear_line_item()
        self.line_item_active_rec_secs = time.monotonic()
        self.state = self.STATE_ROBOT_OFFLINE
        self.last_state = -1
        self.last_dormant_msg = ''

        #3D pose destination for robot moves (output of vision detection or dropoff point)
        self.target_pose : PoseStamped = None

        # timer
        self.timer = self.create_timer(1.0 / self.STATE_MACHINE_RATE_HZ, self.state_machine_callback)
        self.get_logger().info(f'line_item node state machine updating at {self.STATE_MACHINE_RATE_HZ} Hz')


    def clear_line_item(self):
        #clear line item itself
        self.line_item_active = False
        self.quantity = 0
        self.sku = ''
        self.pick_current = 0
        self.pick_total = 0
        self.full_request = {}
        self.autobagger_mode = False
        #reset stats
        self.num_items_moved = 0
        self.pick_start_time_ms = self.get_clock().now()
        self.line_item_start_time_ms = self.get_clock().now()

        # clear expected size
        self.expected_width_val = 0.0
        self.expected_length_val = 0.0
        self.units_val = ""
        self.expected_tol_pct_val = 0.0

    def go_to_dormant(self):
        self.clear_line_item()
        self.state = self.STATE_DORMANT
        self.last_dormant_msg = ''

    # ---------------------------------- state machine ------------------------------------------
    def state_machine_callback(self):
        """Check inputs to potentially advance state machine to pick a line item"""

        if(self.state != self.last_state):
            new_state_str=''
            if(self.state == self.STATE_ROBOT_OFFLINE):
                new_state_str='state: ROBOT OFFLINE, waiting for system monitor and robot ready'
            elif(self.state == self.STATE_DORMANT):
                new_state_str='state: DORMANT, waiting for bin present or line item API request'
            elif(self.state == self.STATE_HAVE_BIN_AND_API_CALL_WAITING_FOR_DEST_TOTE_OR_AUTOBAGGER):
                new_state_str='state: STATE_HAVE_BIN_AND_API_CALL_WAITING_FOR_DEST_TOTE_OR_AUTOBAGGER'
            elif (self.state == self.STATE_START_FIRST_PICK_IN_ORDER):
                new_state_str='state: STATE_START_FIRST_PICK_IN_ORDER'
            elif (self.state == self.STATE_LAUNCH_FIRST_VISION_DETECTION_AND_SELECTION):
                new_state_str='state: STATE_LAUNCH_FIRST_VISION_DETECTION_AND_SELECTION'
            elif (self.state == self.STATE_FIRST_GO_PICK_IN_BIN):
                new_state_str='state: STATE_FIRST_GO_PICK_IN_BIN'
            #elif (self.state == self.STATE_WAIT_FOR_VISION_DETECTION):
            #    new_state_str='state: STATE_WAIT_FOR_VISION_DETECTION'
            #elif (self.state == self.STATE_WAIT_FOR_ITEM_SELECTION):
            #    new_state_str='state: STATE_WAIT_FOR_ITEM_SELECTION'
            #elif (self.state == self.STATE_WAIT_FOR_VISION_DETECTION):
            #    new_state_str='state: STATE_WAIT_FOR_VISION_DETECTION'
            #elif (self.state == self.STATE_AUTOBAGGER_WAIT_FOR_WAITING_FOR_LABEL):
            #    new_state_str='state: STATE_AUTOBAGGER_WAIT_FOR_WAITING_FOR_LABEL'
            #elif (self.state == self.STATE_AUTOBAGGER_WAIT_FOR_LABEL_PRINT_CONF):
            #    new_state_str='state: STATE_AUTOBAGGER_WAIT_FOR_LABEL_PRINT_CONF'
            #elif (self.state == self.STATE_AUTOBAGGER_WAIT_FOR_BAG_OPEN):
            #    new_state_str='state: STATE_AUTOBAGGER_WAIT_FOR_BAG_OPEN'
            elif (self.state == self.STATE_WAIT_FOR_FIRST_PICK_ROBOT_NOT_MOVING):
                new_state_str='state: STATE_WAIT_FOR_FIRST_PICK_ROBOT_NOT_MOVING'
            elif (self.state == self.STATE_WAIT_FOR_PICK_ACTION_ROBOT_TO_BE_MOVING):
                new_state_str='state: STATE_WAIT_FOR_PICK_ACTION_ROBOT_TO_BE_MOVING'
            elif (self.state == self.STATE_WAIT_FOR_PICK_ROBOT_ACTION_FINISHED_STOP_MOVING):
                new_state_str='state: STATE_WAIT_FOR_PICK_ROBOT_ACTION_FINISHED_STOP_MOVING'
            elif (self.state == self.STATE_WAIT_FOR_GOOD_PICK_VACUUM_GRIP):
                new_state_str='state: STATE_WAIT_FOR_GOOD_PICK_VACUUM_GRIP'
            elif (self.state == self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_PICK):
                new_state_str='state: STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_PICK'
            elif (self.state == self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING):
                new_state_str='state: STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING'
            elif (self.state == self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_STOP_MOVING):
                new_state_str='state: STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_STOP_MOVING'
            elif (self.state == self.STATE_WAIT_FOR_MOVE_TO_TOTE_ROBOT_TO_BE_MOVING):
                new_state_str='state: STATE_WAIT_FOR_MOVE_TO_TOTE_ROBOT_TO_BE_MOVING'
            elif (self.state == self.STATE_WAIT_FOR_ROBOT_TO_STOP_AT_TOTE_DROPOFF_POINT):
                new_state_str='state: STATE_WAIT_FOR_ROBOT_TO_STOP_AT_TOTE_DROPOFF_POINT'
            elif (self.state == self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_SUCCESSFUL_DROPOFF):
                new_state_str='state: STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_SUCCESSFUL_DROPOFF'
            elif (self.state == self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_DELIVERY_TO_TOTE):
                new_state_str='state: STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_DELIVERY_TO_TOTE'
            elif (self.state == self.STATE_WAIT_FOR_FULL_RELEASE):
                new_state_str='state: STATE_WAIT_FOR_FULL_RELEASE'
            elif (self.state == self.STATE_LINE_ITEM_COMPLETE):
                new_state_str='state: STATE_LINE_ITEM_COMPLETE'
            elif (self.state == self.STATE_LINE_ITEM_COMPLETE_WAIT_ROBOT_TO_ARRIVE_HOME):
                new_state_str='state: STATE_LINE_ITEM_COMPLETE_WAIT_ROBOT_TO_ARRIVE_HOME'
            elif (self.state == self.STATE_START_NEXT_INDIVIDUAL_PICK_IN_ORDER):
                new_state_str='state: STATE_START_NEXT_INDIVIDUAL_PICK_IN_ORDER'
            elif (self.state == self.STATE_LAUNCH_SECONDARY_VISION_DETECTION_AND_SELECTION):
                new_state_str='state: STATE_LAUNCH_SECONDARY_VISION_DETECTION_AND_SELECTION'
            elif (self.state == self.STATE_WAIT_FOR_SECONDARY_PICK_ROBOT_NOT_MOVING):
                new_state_str='state: STATE_WAIT_FOR_SECONDARY_PICK_ROBOT_NOT_MOVING'
            elif (self.state == self.STATE_SECONDARY_GO_PICK_IN_BIN):
                new_state_str='state: STATE_SECONDARY_GO_PICK_IN_BIN'
            elif (self.state == self.STATE_WAIT_FOR_BIN_TO_LEAVE):
                new_state_str='state: STATE_WAIT_FOR_BIN_TO_LEAVE'
            elif (self.state == self.STATE_TEMP_ENDLESS_LOOP):
                new_state_str='state: STATE_TEMP_ENDLESS_LOOP'
            elif (self.state == self.STATE_AUTOBAGGER_CYCLE):
                new_state_str='state: STATE_AUTOBAGGER_CYCLE'
            elif (self.state == self.STATE_WAIT_FOR_AUTOBAGGER_CYCLE_MOVING):
                new_state_str='state: STATE_WAIT_FOR_AUTOBAGGER_CYCLE_MOVING'
            elif (self.state == self.STATE_WAIT_FOR_AUTOBAGGER_CYCLE_COMPLETE):
                new_state_str='state: STATE_WAIT_FOR_AUTOBAGGER_CYCLE_COMPLETE'
            else:
                new_state_str='state: ****** UNKNOWN STATE *******'
                self.state = self.STATE_ROBOT_OFFLINE
            #display and publish new state
            self.get_logger().info(new_state_str)
            msg_num = Int32()
            msg_num.data = self.state
            msg_str = String()
            msg_str.data = new_state_str
            self.pub_state_machine_num.publish(msg_num)     #/line_item_state_machine_num
            self.pub_state_machine_state.publish(msg_str)   #/line_item_state_machine_state

        self.last_state = self.state



        now = time.monotonic()
       # ------------ offline/startup ---------
        #check all 3 conditions to consider robot online
        if (self.state == self.STATE_ROBOT_OFFLINE) \
                    and self.system_monitor_connected and (now-self.system_monitor_connected_rec_secs < self.ONLINE_TIMEOUT_SECS) \
                    and self.robot_ready and (now-self.robot_ready_rec_secs < self.ONLINE_TIMEOUT_SECS) \
                    and self.robot_ok_for_command and (now-self.robot_ok_for_command_rec_secs < self.ONLINE_TIMEOUT_SECS):
            self.get_logger().info('--robot online--')
            self.go_to_dormant()     #clear flags and timing stats and go to STATE_DORMANT
            
       # ------------ dormant/idle ---------
        #wait for bin to be present and a recent API call to advance to launch pick operation -can wait for tote after item pick
        elif (self.state == self.STATE_DORMANT):
            if self.bin_present and (now-self.bin_present_time_rec_secs < self.BIN_TIMEOUT_SECS) \
              and self.line_item_active and (now-self.line_item_active_rec_secs < self.LINE_ITEM_TIMEOUT_SECS):
                #we have both bin and line item, don't need tote right now
                if (not self.tote_present):
                    self.get_logger().info('  waiting for tote')
                self.state=self.STATE_HAVE_BIN_AND_API_CALL_WAITING_FOR_DEST_TOTE_OR_AUTOBAGGER
                self.last_dormant_msg = ''
            else:
                str='  waiting for '
                if not (self.bin_present and (now-self.bin_present_time_rec_secs < self.BIN_TIMEOUT_SECS)):
                    str+='bin present '
                    if not self.line_item_active:
                        str+='and '
                if not (self.line_item_active and (now-self.line_item_active_rec_secs < self.LINE_ITEM_TIMEOUT_SECS)):
                    str+='line item API request '
                if (not self.tote_present):
                    str+='  (also waiting for tote)'
                if str!=self.last_dormant_msg:
                    self.get_logger().info(str)
                    self.last_dormant_msg=str

        #now require that a destination (tote for now) be ready
        elif (self.state==self.STATE_HAVE_BIN_AND_API_CALL_WAITING_FOR_DEST_TOTE_OR_AUTOBAGGER) \
                    and self.tote_present and (now-self.tote_present_time_rec_secs < self.TOTE_TIMEOUT_SECS):
            #make sure we still have a bin otherwise go back to dormant
            if self.bin_present and (now-self.bin_present_time_rec_secs < self.BIN_TIMEOUT_SECS):
                self.state=self.STATE_START_FIRST_PICK_IN_ORDER
            else:
                #somehow lost bin
                self.get_logger().error('  bin lost or line item API request timed out while waiting for tote')
                self.go_to_dormant()
                
        # ------------ vision detection sequence for FIRST item -----------
        elif (self.state==self.STATE_START_FIRST_PICK_IN_ORDER):
            #start the clock and launch the process
            self.line_item_start_time_ms = self.get_clock().now()
            self.state=self.STATE_LAUNCH_FIRST_VISION_DETECTION_AND_SELECTION
           
        elif (self.state==self.STATE_LAUNCH_FIRST_VISION_DETECTION_AND_SELECTION):
            self.target_pose = self.call_vision_detection_and_selection_service(timeout_sec=5.0)   #calls /get_best_pick service
            if self.target_pose is not None:
                self.get_logger().info(f"  /get_best_pick service chose ({self.target_pose.pose.position.x:.3f}, {self.target_pose.pose.position.y:.3f}, {self.target_pose.pose.position.z:.3f})")
                self.state=self.STATE_FIRST_GO_PICK_IN_BIN
            else:
                self.get_logger().warn('Error calling /get_best_pick ROS2 service')
                # TODO - decide what to do if no pick found
                #for now, end line item
                #send BIN_RETURN message to WMS
                self.call_wms_close_bin()
                self.get_logger().info('        *** send BIN_RETURN message to WMS **')
                self.get_logger().info('  no pick found, ending line item')
                self.state=self.STATE_WAIT_FOR_BIN_TO_LEAVE
           
        elif (self.state==self.STATE_FIRST_GO_PICK_IN_BIN):
            #ok to launch pick action                        
            self.get_logger().info(f'======== LINE ITEM {self.pick_current}/{self.pick_total} IN ORDER STARTED ========')
            self.get_logger().info(f'-------- {self.num_items_moved}/{self.quantity}  items moved in this line item ---------')
            self.get_logger().info('  waiting for robot to be not moving')
            self.state=self.STATE_WAIT_FOR_FIRST_PICK_ROBOT_NOT_MOVING

        #make sure robot is not moving before issuing URscript
        elif (self.state==self.STATE_WAIT_FOR_FIRST_PICK_ROBOT_NOT_MOVING) \
                    and (not self.robot_moving) and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.call_bool_service('/set_red_light', True)
            self.tote_owned_by_robot = True
            self.get_logger().info('  robot is not moving, sending script to UR')
            #go pick from bin using target_pose obtained from vision detection
            #if(self.call_robot_move_service_with_3d_target(self.move_client_home_to_bin, self.target_pose, timeout_sec=2.0, move_timeout_sec=20.0)):
            if(self.call_robot_move_service_with_3d_target("/robot_arm_move_from_home_to_bin_pick", 
                                                           self.target_pose, 
                                                           timeout_sec=2.0, move_timeout_sec=20.0)):
                # script has been sent, now wait for robot to start moving
                self.get_logger().info('  URscript issued by /robot_arm_move_from_home_to_bin_pick, waiting for robot to start moving')
                self.state=self.STATE_WAIT_FOR_PICK_ACTION_ROBOT_TO_BE_MOVING
            else:
                self.get_logger().warn('Error calling /robot_arm_move_from_home_to_bin_pick ROS2 service')
                self.state=self.STATE_LAUNCH_FIRST_VISION_DETECTION_AND_SELECTION   #try vision detection again

        # ------------ main pick sequence -for all picks (FIRST and LATTER items) -----------
        #we sent control script to robot, now wait for robot to start moving
        elif (self.state==self.STATE_WAIT_FOR_PICK_ACTION_ROBOT_TO_BE_MOVING) \
                    and self.robot_moving and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  robot started moving, waiting for URscript to end and robot to stop moving')
            self.state=self.STATE_WAIT_FOR_PICK_ROBOT_ACTION_FINISHED_STOP_MOVING

        #wait for robot to complete movement script sent by '/robot_arm_move_from_home_to_bin_pick'    
        elif(self.state==self.STATE_WAIT_FOR_PICK_ROBOT_ACTION_FINISHED_STOP_MOVING) \
                    and (not self.robot_moving) and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  robot has stopped moving, item pick from bin complete')
            self.delay_start=time.monotonic()   #start timer for short delay to allow vacuum to come on
            self.state=self.STATE_WAIT_FOR_GOOD_PICK_VACUUM_GRIP

        #wait for good vacuum grip, if so move to destination dropoff (tote)
        elif(self.state==self.STATE_WAIT_FOR_GOOD_PICK_VACUUM_GRIP) \
                    and (time.monotonic()-self.delay_start)>self.config.get('pick_suction_on_get_grip_delay_time',0.3):
            suction_sensor_enabled = self.config.get('suction_sensor_enabled', True)
            if not suction_sensor_enabled:
                self.get_logger().info('  suction sensor disabled, assuming good grip')
                grip_ok = True
            else:
                self.get_logger().info(f'  suction_grasp_quality={self.suction_grasp_quality} (GOOD_GRIP={GripQuality.GOOD_GRIP}, PARTIAL_GRIP={GripQuality.PARTIAL_GRIP}, NO_GRIP={GripQuality.NO_GRIP})')
                grip_ok = (self.suction_grasp_quality==GripQuality.GOOD_GRIP) or (self.suction_grasp_quality==GripQuality.PARTIAL_GRIP)
            if grip_ok:
                self.get_logger().info('  sufficient vacuum grip confirmed')
                #move item from bin to tote
                if(self.call_robot_move_service_with_3d_target('/robot_arm_move_from_bin_thru_home_to_tote', self.target_pose, timeout_sec=2.0, move_timeout_sec=20.0)):
                    self.get_logger().info('  URscript issued by /robot_arm_move_from_bin_thru_home_to_tote, waiting to reach dropoff point')
                    self.state=self.STATE_WAIT_FOR_MOVE_TO_TOTE_ROBOT_TO_BE_MOVING
                else:
                    self.get_logger().warn('Error calling /robot_arm_move_from_bin_thru_home_to_tote ROS2 service')
                    self.get_logger().info('  moving back to home position')
                    self.call_trigger_service('/robot_arm_move_from_bin_to_home_position', timeout_sec=2.0, move_timeout_sec=20.0)
                    self.state=self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING
            else:
                self.get_logger().warn('  failed vacuum grip, retrying line item pick')
                self.call_trigger_service('/robot_arm_drop_item', timeout_sec=2.0, move_timeout_sec=20.0)
                self.state=self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_PICK

        # ------------ failed pick ---------
        #turned off vacuum after failed pick, wait for suction to stop
        elif (self.state==self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_PICK) and not self.vacuum_on:
            self.get_logger().info('  vacuum stopped after failed pick, moving back to home position')
            self.call_trigger_service('/robot_arm_move_from_bin_to_home_position', timeout_sec=2.0, move_timeout_sec=20.0)
            self.state=self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING

        # ------------ retry after failed pick or item drop ---------
        #moving back to home after failed pick, wait for robot to start moving
        # -also come here after failed secondary (2nd, 3rd, etc. item in line item) pick detection attempt
        elif (self.state==self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING) \
                    and self.robot_moving and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  robot started moving, waiting for URscript to end and robot to stop moving')
            self.state=self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_STOP_MOVING

        #waiting to arrive back to home after failed pick, wait for robot to stop moving    
        elif(self.state==self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_STOP_MOVING) \
                    and (not self.robot_moving) and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  robot has stopped moving, arrived back at home position to retry pick')
            self.state=self.STATE_HAVE_BIN_AND_API_CALL_WAITING_FOR_DEST_TOTE_OR_AUTOBAGGER

        # ------------ pick successful: move to tote ---------
        #successfully moving to dropoff tote, wait for robot to start moving
        elif (self.state==self.STATE_WAIT_FOR_MOVE_TO_TOTE_ROBOT_TO_BE_MOVING) \
                    and self.robot_moving and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  robot started moving, waiting for URscript to end and robot to stop moving')
            self.state=self.STATE_WAIT_FOR_ROBOT_TO_STOP_AT_TOTE_DROPOFF_POINT

        #waiting to arrive at dropoff tote, wait for robot to stop moving
        elif(self.state==self.STATE_WAIT_FOR_ROBOT_TO_STOP_AT_TOTE_DROPOFF_POINT) \
                    and (not self.robot_moving) and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  robot has stopped moving, arrived at tote dropoff point')
            self.get_logger().info('  check if we lost item during motion to tote dropoff point')
            #did we drop it?
            suction_sensor_enabled = self.config.get('suction_sensor_enabled', True)
            if not suction_sensor_enabled:
                self.get_logger().info('  suction sensor disabled, assuming good grip at tote')
                grip_ok = True
            else:
                grip_ok = (self.suction_grasp_quality==GripQuality.GOOD_GRIP) or (self.suction_grasp_quality==GripQuality.PARTIAL_GRIP)
            if grip_ok:
                self.get_logger().info('  OK: sufficient vacuum grip confirmed, did not lose item. Releasing vacuum')
                self.call_trigger_service('/robot_arm_drop_item', timeout_sec=2.0, move_timeout_sec=20.0)
                self.delay_start=time.monotonic()   #start timer for short delay to allow vacuum to turn off after drop
                self.state=self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_SUCCESSFUL_DROPOFF
            else:
                self.get_logger().warn('  failed vacuum grip, retrying line item pick')
                #turn off vacuum since we're not holding item anyways
                self.call_trigger_service('/robot_arm_drop_item', timeout_sec=2.0, move_timeout_sec=20.0)
                self.state=self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_DELIVERY_TO_TOTE

        # ------------ drop failure ---------
        #turned off vacuum after failed carry, wait for suction to stop
        elif (self.state==self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_FAILED_DELIVERY_TO_TOTE) \
                    and not self.vacuum_on:
            self.get_logger().info('  vacuum stopped after failed delivery to tote, moving back to home position')
            self.call_trigger_service('/robot_arm_move_from_tote_to_home_position', timeout_sec=2.0, move_timeout_sec=20.0)
            self.state=self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING

        # ------------ transport and dropoff at tote successful: pick again or stop ---------
        elif(self.state==self.STATE_WAIT_FOR_SUCTION_TO_TURN_OFF_AFTER_SUCCESSFUL_DROPOFF) \
                    and (time.monotonic()-self.delay_start)>(1.0 if not self.config.get('suction_sensor_enabled', True) else self.config.get('drop_suction_off_delay_time',0.1)):
            #successful dropoff
            #movement stats
            self.num_items_moved += 1
            elapsed_secs = ( (self.get_clock().now() - self.pick_start_time_ms).nanoseconds ) / 1e9  #conv nSec to seconds
            secs_per_item = elapsed_secs
            if(self.num_items_moved>0): secs_per_item = elapsed_secs/self.num_items_moved   #avoid div by zero
            self.get_logger().info(f'-------- {self.num_items_moved}/{self.quantity}  items moved in this line item ---------')
            self.get_logger().info(f'--- total pick duration {elapsed_secs:.1f}, {secs_per_item:.1f} secs/item ---')
            #are we done all the picks in this line item?
            if(self.num_items_moved < self.quantity):
                #not done, go pick another item
                # -is bin still there?
                if not self.bin_present:
                    #TODO: send error message to WMS about bin leaving early before line item pick fully complete
                    self.get_logger().error('  *******************************************************************')
                    self.get_logger().error('  *** ERROR ***bin left before next item pick, aborting line item ***')
                    self.get_logger().error('  *******************************************************************')
                    #TODO what do do in this case?  For now just consider line item done
                    self.get_logger().info(f'***  ENDING LINE ITEM INCOMPLETE: only {self.num_items_moved}/{self.quantity} items moved ***')
                    self.state=self.STATE_LINE_ITEM_COMPLETE
                else:
                    #thankfully bin is still there, go pick another item
                    self.state=self.STATE_START_NEXT_INDIVIDUAL_PICK_IN_ORDER
            else:
                #all items picked in line item
                elapsed_secs = ( (self.get_clock().now() - self.line_item_start_time_ms).nanoseconds ) / 1e9  #conv nSec to seconds
                secs_per_item = elapsed_secs
                if(self.num_items_moved>0): secs_per_item = elapsed_secs/self.num_items_moved   #avoid div by zero
                #if this is the last line item in an order, let the human/AMR take away the tote
                #-turn on green light above tote so human can take it away (if there wasn't a tote error)
                if (self.pick_current == self.pick_total):
                    self.get_logger().info('=========================================================================')
                    self.get_logger().info(f'=== ***  Last line item ({self.num_items_moved}/{self.quantity}) in order - turn on green light above tote *** ===')
                    self.get_logger().info('=========================================================================')
                    if not self.line_item_tote_error:
                        self.call_bool_service('/set_green_light', True)
                        self.call_bool_service('/set_red_light', False)
                        self.tote_owned_by_robot = False
                        self.line_item_active = False
                    # Cycle autobagger only on last line item of order
                    if self.autobagger_mode:
                        self.get_logger().info('  order complete with autobagger mode, cycling autobagger')
                        self.state=self.STATE_AUTOBAGGER_CYCLE
                    else:
                        self.state=self.STATE_LINE_ITEM_COMPLETE
                else:
                    self.state=self.STATE_LINE_ITEM_COMPLETE


        # ------------ second, third, etc. picks within same line item ---------
        elif (self.state==self.STATE_START_NEXT_INDIVIDUAL_PICK_IN_ORDER):
            self.state=self.STATE_LAUNCH_SECONDARY_VISION_DETECTION_AND_SELECTION
           
        elif (self.state==self.STATE_LAUNCH_SECONDARY_VISION_DETECTION_AND_SELECTION):
            self.target_pose = self.call_vision_detection_and_selection_service(timeout_sec=5.0)   #calls /get_best_pick service
            if self.target_pose is not None:
                self.get_logger().info(f"  /get_best_pick service chose ({self.target_pose.pose.position.x:.3f}, {self.target_pose.pose.position.y:.3f}, {self.target_pose.pose.position.z:.3f})")
                self.state=self.STATE_SECONDARY_GO_PICK_IN_BIN
            else:
                self.get_logger().warn('Error calling /get_best_pick ROS2 service, going to home to try again')
                self.call_trigger_service('/robot_arm_move_from_tote_to_home_position', timeout_sec=2.0, move_timeout_sec=20.0)
                self.state=self.STATE_WAIT_FOR_RETRY_MOVE_TO_HOME_ROBOT_TO_BE_MOVING    #after get home, follow same retry pick sequence as failed bin pick
           
        elif (self.state==self.STATE_SECONDARY_GO_PICK_IN_BIN):
            #ok to launch pick action                        
            self.get_logger().info(f'======== LINE ITEM {self.pick_current}/{self.pick_total} IN ORDER STARTED ========')
            self.get_logger().info(f'-------- {self.num_items_moved}/{self.quantity}  items moved in this line item ---------')
            self.get_logger().info('  waiting for robot to be not moving')
            self.state=self.STATE_WAIT_FOR_SECONDARY_PICK_ROBOT_NOT_MOVING

        #make sure robot is not moving before issuing URscript
        elif (self.state==self.STATE_WAIT_FOR_SECONDARY_PICK_ROBOT_NOT_MOVING) \
                    and (not self.robot_moving) and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            #red light and tote ownership already set from first pick, but do again to be safe
            self.call_bool_service('/set_red_light', True)
            self.tote_owned_by_robot = True
            self.get_logger().info('  robot is not moving, sending script to UR')
            #go pick from bin using target_pose obtained from vision detection
            #if(self.call_robot_move_service_with_3d_target(self.move_client_home_to_bin, self.target_pose, timeout_sec=2.0, move_timeout_sec=20.0)):
            if(self.call_robot_move_service_with_3d_target("/robot_arm_move_from_tote_thru_home_to_pick_from_bin", 
                                                           self.target_pose, 
                                                           timeout_sec=2.0, move_timeout_sec=20.0)):
                # script has been sent, now wait for robot to start moving
                self.get_logger().info('  URscript issued by /robot_arm_move_from_tote_thru_home_to_pick_from_bin, waiting for robot to start moving')
                self.state=self.STATE_WAIT_FOR_PICK_ACTION_ROBOT_TO_BE_MOVING
            else:
                self.get_logger().warn('Error calling /robot_arm_move_from_tote_thru_home_to_pick_from_bin ROS2 service')
                self.state=self.STATE_TEMP_ENDLESS_LOOP
             

        # ------------ autobagger cycle (only after last line item in order) ---------
        elif(self.state==self.STATE_AUTOBAGGER_CYCLE):
            self.call_trigger_service('/robot_arm_cycle_autobagger', timeout_sec=2.0, move_timeout_sec=30.0)
            self.state=self.STATE_WAIT_FOR_AUTOBAGGER_CYCLE_MOVING

        elif(self.state==self.STATE_WAIT_FOR_AUTOBAGGER_CYCLE_MOVING) \
                    and self.robot_moving and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  autobagger cycle started, waiting for cycle to complete')
            self.state=self.STATE_WAIT_FOR_AUTOBAGGER_CYCLE_COMPLETE

        elif(self.state==self.STATE_WAIT_FOR_AUTOBAGGER_CYCLE_COMPLETE) \
                    and (not self.robot_moving) and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  autobagger cycle complete')
            self.state=self.STATE_LINE_ITEM_COMPLETE

        # ------------ line item complete, close bin, return to home ---------
        elif(self.state==self.STATE_LINE_ITEM_COMPLETE):
            elapsed_secs = ( (self.get_clock().now() - self.line_item_start_time_ms).nanoseconds ) / 1e9  #conv nSec to seconds
            secs_per_item = elapsed_secs
            if(self.num_items_moved>0): secs_per_item = elapsed_secs/self.num_items_moved   #avoid div by zero
            self.get_logger().info(f'======== total line item duration {elapsed_secs:.1f}, {secs_per_item:.1f} secs/item ---')
            #tell 'api_node' to send BIN_RETURN message to WMS
            self.call_wms_close_bin()
            self.get_logger().info('        *** send BIN_RETURN message to WMS **')
            #move to home
            self.call_trigger_service('/robot_arm_move_from_tote_to_home_position', timeout_sec=2.0, move_timeout_sec=20.0)
            self.state=self.STATE_LINE_ITEM_COMPLETE_WAIT_ROBOT_TO_ARRIVE_HOME

        #wait to reach home, wait for robot to stop moving    
        elif(self.state==self.STATE_LINE_ITEM_COMPLETE_WAIT_ROBOT_TO_ARRIVE_HOME) \
                    and (not self.robot_moving) and (now-self.robot_moving_rec_secs < self.ROBOT_MSG_TIMEOUT_SECS):
            self.get_logger().info('  robot has stopped moving, arrived back at home')
            if not self.bin_present:
                self.get_logger().info('  waiting for bin to retract back into ASRS before considering another line item ')
            self.state=self.STATE_WAIT_FOR_BIN_TO_LEAVE

        #line item complete, wait for bin to retract (port to clear) before considering another line item 
        elif self.state==self.STATE_WAIT_FOR_BIN_TO_LEAVE \
            and (not self.bin_present and (now-self.bin_present_time_rec_secs < self.BIN_TIMEOUT_SECS)):
                self.get_logger().info('  bin retracted (port closed), go to dormant state awaiting next line item')
                self.go_to_dormant()




    # -------------------------- ROS2 service callbacks ------------------------
    # line item instructions via API from WMS
    def ros_service_line_item_callback(self, request, response):
        self.get_logger().debug(f'request = {request}')

        if self.state!=self.STATE_DORMANT:
            self.get_logger().error('Cannot handle new line item request, busy with current operation')
            response.success = False
            response.message = 'Robot arm and port busy with current operation'
        else:
            # we can handle a new line item
            #-store line item info from ROS2 service request (passing along from REST API call by WMS to 'api_node')
            self.line_item_active = True
            self.line_item_active_rec_secs = time.monotonic()

            self.quantity =     getattr(request, 'quantity', 0)
            self.sku =          getattr(request, 'sku', '')
            self.pick_current = getattr(request, 'pick_current', 1)  # Default to 1 if not present
            self.pick_total =   getattr(request, 'pick_total', 1)    # Default to 1 if not present

            # store expected size info
            width_val = getattr(request, 'expected_width', 0.0)
            self.expected_width_val = float(width_val) if isinstance(width_val, (int, float)) and width_val > 0 else 0.0

            length_val = getattr(request, 'expected_length', 0.0)
            self.expected_length_val = float(length_val) if isinstance(length_val, (int, float)) and length_val > 0 else 0.0

            self.units_val = getattr(request, 'units', '')

            tol_val = getattr(request, 'tolerance_pct', 0.0)
            self.expected_tol_pct_val = float(tol_val) if isinstance(tol_val, (int, float)) else 0.0

            # Store full request data as dictionary
            self.autobagger_mode = getattr(request, 'autobagger_mode', False)

            self.full_request = {
                'sku': self.sku,
                'quantity': self.quantity,
                'pick_current': self.pick_current,
                'pick_total': self.pick_total,
                'expected_width': self.expected_width_val,
                'expected_length': self.expected_length_val,
                'units': self.units_val,
                'expected_tolerance_pct': self.expected_tol_pct_val,
                'zpl_data_base64': getattr(request, 'zpl_data_base64', ''),
                'autobagger_mode': self.autobagger_mode
            }

            self.get_logger().info(
                f"  received line item request: SKU={self.sku}, "
                f"Quantity={self.quantity}, Pick Current={self.pick_current}, Pick Total={self.pick_total},")
            self.get_logger().info(
                f"                              Expected Width={self.expected_width_val}, Expected Length={self.expected_length_val},")
            self.get_logger().info(
                f"                              Units={self.units_val}, Expected Tolerance={self.expected_tol_pct_val},")
            self.get_logger().info(
                f"                              Label (zpl_data_base64)={'provided' if self.full_request['zpl_data_base64'] else 'none'}",)
            self.get_logger().info(
                f"                              Autobagger mode={self.autobagger_mode}")

            # write ZPL if provided — only send to autobagger on first line item (pick_current==1)
            if self.full_request['zpl_data_base64']:
                #write to a unique file
                zpl_bytes = base64.b64decode(self.full_request['zpl_data_base64'])
                timestamp_str = datetime.now().strftime("%Y%m%d_%H%M%S")
                label_filename = f"label_{self.sku}_{timestamp_str}.zpl"
                with open(label_filename, 'wb') as label_file:
                    label_file.write(zpl_bytes)
                self.get_logger().info(f"  wrote label ZPL data to file: {label_filename}")
                # Send ZPL to printer only on first line item in order
                if self.pick_current == 1:
                    self.send_zpl_to_printer(zpl_bytes)
                    self.get_logger().info(f"  sent ZPL to printer (pick_current=1)")
                else:
                    self.get_logger().info(f"  skipping ZPL print (pick_current={self.pick_current}, not first line item)")
            #reset pick stats
            response.success = True
            response.message = f"Line item initiated for SKU {request.sku}, quantity {request.quantity}"
        #reply OK to ROS2 service call
        return response

           

    # -------------------------- label printer --------------------------
    def send_zpl_to_printer(self, zpl_bytes):
        """Send ZPL data to the label printer over TCP socket."""
        if not self.printer_ip:
            self.get_logger().warn("Label printer IP not configured, skipping print")
            return
        try:
            with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
                s.settimeout(5.0)
                s.connect((self.printer_ip, self.printer_port))
                s.sendall(zpl_bytes)
            self.get_logger().info(f"  sent ZPL to printer at {self.printer_ip}:{self.printer_port}")
        except Exception as e:
            self.get_logger().error(f"  failed to send ZPL to printer: {e}")

    # -------------------------- topic callbacks ------------------------
    # --- robot online/offline ---
    # -system state topics   -make sure system_monitor, robot script transmitter socket and robot is ready to be online
    def system_monitor_connected_callback(self,msg):
        self.system_monitor_connected = msg.data
        self.system_monitor_connected_rec_secs = time.monotonic()
        if(not self.system_monitor_connected):  self.state = self.STATE_ROBOT_OFFLINE

    def robot_ready_callback(self,msg):
        self.robot_ready = msg.data
        self.robot_ready_rec_secs = time.monotonic()
        if(not self.robot_ready):  self.state = self.STATE_ROBOT_OFFLINE

    def robot_ok_for_command_callback(self,msg):
        self.robot_ok_for_command = msg.data
        self.robot_ok_for_command_rec_secs = time.monotonic()
        if(not self.robot_ok_for_command):  self.state = self.STATE_ROBOT_OFFLINE


    # --- physical sensors and flags using PLC registers ---
    def bin_present_callback(self,msg):
        self.bin_present = msg.data
        self.bin_present_time_rec_secs = time.monotonic()
        if(self.bin_present!=self.last_bin_present):  
            if(self.bin_present): self.get_logger().info('bin arrived')
            else:                 self.get_logger().info('bin retracted')
        self.last_bin_present=self.bin_present


    def tote_present_callback(self,msg):
        # Tote gating disabled — always treat as present, ignore sensor edges
        self.tote_present = True
        self.tote_present_time_rec_secs = time.monotonic()


    def robot_moving_callback(self,msg):
        self.robot_moving = msg.data
        self.robot_moving_rec_secs = time.monotonic()

    def robot_in_or_over_bin_callback(self,msg):
        self.robot_in_or_over_bin = msg.data
        self.robot_in_or_over_bin_rec_secs = time.monotonic()

    def vacuum_on_callback(self,msg):
        self.vacuum_on = msg.data

    def suction_grasp_quality_callback(self, msg):
        self.suction_grasp_quality = msg.quality 

        
    # -------------------------- outgoing API calls ------------------------
    #tell WMS to close bin after line item complete
    def call_wms_close_bin(self):
        """Send close bin request directly to WMS"""
        close_bin_url = self.wms_close_bin_url
        try:
            self.get_logger().info(f"  sending close_bin request to {close_bin_url}")
            import requests
            wms_response = requests.post(close_bin_url,
                                       headers={'Authorization':
                                               'Token 9feadca40b9655b8575ae03c384c179d9e02fbe8'},
                                       json=None)
            if wms_response.status_code == 200:
                self.get_logger().info("        *** close_bin request successful, response: " + wms_response.text)
            else:
                self.get_logger().error(f"close_bin request failed with status code {wms_response.status_code}" + wms_response.text)
        except Exception as e:
            self.get_logger().error(f"Error sending close_bin request: {e}")


    #send the tote's barcode to WMS
    def call_wms_send_tote_barcode(self):
        """Send tote barcode to WMS"""
        return
        #add tote barcode to original incoming line_item
        original_request_with_tote_barcode = self.full_request
        original_request_with_tote_barcode['tote_barcode'] = self.tote_barcode
        #
        #send_tote_barcode_url = 'https://api.cytronic.ai/picker/send_tote_barcode'
        send_tote_barcode_url = 'http://localhost:5001/api/send_tote_barcode'
        try:
            self.get_logger().info(f"Sending send_tote_barcode request to {send_tote_barcode_url}")
            import requests
            wms_response = requests.post(send_tote_barcode_url,
                                       headers={'Authorization':
                                               'Token 9feadca40b9655b8575ae03c384c179d9e02fbe8'},
                                       json=original_request_with_tote_barcode)
            if wms_response.status_code == 200:
                self.get_logger().info("        *** send_tote_barcode request successful, response: " + wms_response.text)
            else:
                self.get_logger().error(f"send_tote_barcode request failed with status code {wms_response.status_code}" + wms_response.text)
        except Exception as e:
            self.get_logger().error(f"Error sending send_tote_barcode request: {e}")



   # -------------------------- outgoing ROS2 service calls ------------------------

    def call_robot_move_service_with_3d_target(self, service_name, 
                                               pose: PoseStamped, 
                                               timeout_sec=2.0, move_timeout_sec=20.0) -> bool:
        """Call a service in 'robot_server'"""
        # Create a temporary node for this service call
        temp_node_name = f'temp_robmove_client_{int(time.time())}'
        #self.get_logger().info(f'Creating temporary node {temp_node_name}')
        try:
            # Initialize a temporary node
            temp_node = Node(temp_node_name)
            temp_client = temp_node.create_client(MoveRobot, service_name)            
            #self.get_logger().info('Waiting for {service_name} service...')
            if not temp_client.wait_for_service(timeout_sec):
                raise RuntimeError(f"  {service_name} service not available")
            self.get_logger().info(f'  called {service_name} service for detection and robot script send')
            # Build request
            request = MoveRobot.Request()
            request.target_pose = pose
            #self.get_logger().info(f'Sending {service_name} request')
            # Send the request
            future = temp_client.call_async(request)            
            # Wait for the result synchronously
            #self.get_logger().info(f'Waiting for {service_name} response')
            timeout_count = 0
            max_timeout_count = move_timeout_sec/0.1  #200 for 20 secs max           
            while not future.done() and timeout_count < max_timeout_count:
                rclpy.spin_once(temp_node, timeout_sec=0.1)
                timeout_count += 1            
            if not future.done():
                raise TimeoutError(f"  {service_name} service call timed out")            
            result = future.result()
            self.get_logger().info(f'  service responded with: ' + str(result.success) + ':' + result.message)
            # Clean up the temporary node
            temp_node.destroy_node()
            return True
        except Exception as e:
            self.get_logger().error(f'Error in {service_name} service call: {str(e)}')
            raise


    def call_trigger_service(self, service_name, 
                             timeout_sec=2.0, move_timeout_sec=20.0):
        # Create a temporary node for this service call
        temp_node_name = f'temp_trigger_client_{int(time.time())}'
        #self.get_logger().info(f'Creating temporary node {temp_node_name}')
        try:
            # Initialize a temporary node
            temp_node = Node(temp_node_name)
            temp_client = temp_node.create_client(Trigger, service_name)            
            #self.get_logger().info('Waiting for test_pick service...')
            if not temp_client.wait_for_service(timeout_sec):
                raise RuntimeError(f"{service_name} service not available")
            self.get_logger().info(f'  called {service_name} service')
            request = Trigger.Request()
            #self.get_logger().info(f'Sending {service_name} request')
            # Send the request
            future = temp_client.call_async(request)            
            # Wait for the result synchronously
            #self.get_logger().info(f'Waiting for {service_name} response')
            timeout_count = 0
            max_timeout_count = move_timeout_sec/0.1  #200 for 20 secs max           
            while not future.done() and timeout_count < max_timeout_count:
                rclpy.spin_once(temp_node, timeout_sec=0.1)
                timeout_count += 1            
            if not future.done():
                raise TimeoutError(f"{service_name} service call timed out")            
            result = future.result()
            self.get_logger().info(f'  service responded with: {result.success}:{result.message}')
            # Clean up the temporary node
            temp_node.destroy_node()
            return True
        except Exception as e:
            self.get_logger().error(f'Error in {service_name} service call: {str(e)}')
            raise


    def call_bool_service(self, service_name, value, timeout_sec=2.0):
        return
        """Generic function to call a SetBool service
        Args:
            service_name (str): The name of the service (e.g., '/set_white_light')
            value (bool): The boolean value to send
            timeout_sec (float): Maximum time to wait for response
        Returns:
            bool: True if service call succeeded, False otherwise
        """
        #self.get_logger().info(f'Calling service {service_name} with value {value}')
        
        # Create a temporary node for this service call
        temp_node_name = f'temp_service_client_{int(time.time())}'
        temp_node = Node(temp_node_name)
        temp_client = temp_node.create_client(SetBool, service_name)      
        try:
            # Wait for service
            if not temp_client.wait_for_service(timeout_sec=1.0):
                self.get_logger().error(f'Service {service_name} not available')
                return False
            
            # Send request
            request = SetBool.Request()
            request.data = value
            future = temp_client.call_async(request)
            
            # Wait for response with timeout
            timeout_count = 0
            max_count = int(timeout_sec / 0.1)  # Convert timeout to 100ms intervals
            while not future.done() and timeout_count < max_count:
                rclpy.spin_once(temp_node, timeout_sec=0.1)
                timeout_count += 1
            
            if future.done():
                result = future.result()
                #self.get_logger().info(f'Service response from {service_name}: {result.message}')
                return result.success
            else:
                self.get_logger().warn(f'Service call to {service_name} timed out')
                return False              
        finally:
            # Always clean up
            temp_node.destroy_node()


    def call_vision_detection_and_selection_service(self, timeout_sec=5.0) -> Optional[PoseStamped]:
        """Call best_pick service to get the optimal pick pose (now passes size-gate args if available)."""
        self.get_logger().info('  calling /get_best_pick for pose to grab item from bin')
        
        # Create a temporary node for this service call
        temp_node_name = f'temp_best_pick_client_{int(time.time())}'
        self.get_logger().info(f'Creating temporary node {temp_node_name}')
        
        try:
            # Initialize a temporary node
            temp_node = Node(temp_node_name)
            temp_client = temp_node.create_client(BestPick, '/get_best_pick')
            
            self.get_logger().info('Waiting for best_pick service...')
            if not temp_client.wait_for_service(timeout_sec=timeout_sec):
                self.get_logger().error("Best pick service not available")
                temp_node.destroy_node()
                return None
            
            request = BestPick.Request()

            request.expected_width   = float(self.expected_width_val)
            request.expected_length   = float(self.expected_length_val)
            request.tolerance_pct     = float(self.expected_tol_pct_val)
            request.units             = self.units_val or ''

            self.get_logger().info('Sending best_pick request')
            
            # Send the request
            future = temp_client.call_async(request)
            
            # Wait for the result synchronously
            self.get_logger().info('Waiting for best_pick response')
            timeout_count = 0
            max_timeout_count = 100  # 10 seconds max
            
            while not future.done() and timeout_count < max_timeout_count:
                rclpy.spin_once(temp_node, timeout_sec=0.1)
                timeout_count += 1
            
            if not future.done():
                self.get_logger().error("Best pick service call timed out")
                temp_node.destroy_node()
                return None
            
            result = future.result()
            self.get_logger().info('Got best_pick response successfully')
            
            # Clean up the temporary node
            temp_node.destroy_node()
            
            # Check response
            if not result.success:
                self.get_logger().error(f"Best pick failed: {result.message}")
                return None
            
            # Check if we got a detection
            if not result.detection :
                self.get_logger().error("No best pick returned")
                return None
            
            # Get the best detection (should be only one)
            best = result.detection
            
            # Build pose from the best detection
            pose = PoseStamped()
            pose.header.frame_id = "base"
            pose.pose.position.x = float(best.base_x)
            pose.pose.position.y = float(best.base_y)
            pose.pose.position.z = float(best.base_z)
            pose.pose.orientation.w = 1.0
            
            self.get_logger().info(f"Got best pick at [{pose.pose.position.x:.3f}, {pose.pose.position.y:.3f}, {pose.pose.position.z:.3f}]")
            
            return pose
            
        except Exception as e:
            self.get_logger().error(f'Error in best_pick service call: {str(e)}')
            return None


def main(args=None):
    from cypick.singleton import acquire_lock
    acquire_lock('line_item')
    rclpy.init(args=args)
    service_server = LineItemServer()
    rclpy.spin(service_server)
    service_server.destroy_node()
    rclpy.shutdown()
if __name__ == '__main__':
    main()

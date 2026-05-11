from launch import LaunchDescription
from launch.actions import ExecuteProcess
from launch.substitutions import LaunchConfiguration
from launch.actions import DeclareLaunchArgument
from ament_index_python.packages import get_package_share_directory
import os
import launch.logging

def generate_launch_description():
    # Use absolute path to the script
    script_path = '/home/ros2/autobag/src/cypick/cypick/detection_server_node.py'
    
    # Log the script path for debugging
    launch.logging.get_logger('detection_server.launch').info(f"Script path: {script_path}")
    
    return LaunchDescription([
        # Launch arguments
        DeclareLaunchArgument(
            'use_sim_time',
            default_value='false',
            description='Use simulation clock if true'),
            
        # Run Python script directly
        ExecuteProcess(
            cmd=['python3', script_path],
            name='detection_server',
            output='screen'
        )
    ])

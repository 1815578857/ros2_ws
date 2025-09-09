#!/usr/bin/env python3

from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='cv',
            executable='cv_node',
            name='cv_node',
            output='screen',
            parameters=[],
            remappings=[
                # 可以在这里重新映射话题名称
                # ('/camera/image_raw', '/your_camera_topic')
            ]
        )
    ])

from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import ExecuteProcess

def generate_launch_description():
    return LaunchDescription([
        # 启动简单机器人控制器
        Node(
            package='ssr_cpp',
            executable='simple_robot_controller',
            name='simple_robot_controller',
            output='screen'
        ),
        
        # 可选：启动带避障的机器人控制器
        # Node(
        #     package='ssr_cpp',
        #     executable='robot_controller',
        #     name='robot_controller',
        #     output='screen'
        # ),
    ])

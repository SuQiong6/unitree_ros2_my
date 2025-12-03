"""
    launch文件需要集成的功能：
        1. 机器人模型可视化；
        2. 速度消息桥接；
        3. 里程计消息发布、广播里程计坐标变化、发布关节状态信息。
"""

from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

import os


def generate_launch_description():
    go2_desc_pkg = get_package_share_directory("go2_description")

    return LaunchDescription([
        # 1. 机器人模型可视化
        IncludeLaunchDescription(
            launch_description_source=PythonLaunchDescriptionSource(
                launch_file_path=os.path.join(go2_desc_pkg, "launch", "display.launch.py")
            )
        ),
        # 2. 包含rviz2
        Node(
            package="rviz2",
            executable="rviz2",
            arguments=["-d", ]
        )
    ])

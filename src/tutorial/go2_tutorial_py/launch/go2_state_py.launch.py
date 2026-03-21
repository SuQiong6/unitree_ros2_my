"""
    1. 启动驱动
    2. 加载位置获取节点
"""

from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from ament_index_python import get_package_share_directory
import os


def generate_launch_description():
    go2_driver_pkg = get_package_share_directory("go2_driver")
    go2_tutorial_py_pkg = get_package_share_directory("go2_tutorial_py")
    threhold_argument = DeclareLaunchArgument(
        name="threshold",
        default_value="0.5"
    )

    return LaunchDescription([
        threhold_argument,
        IncludeLaunchDescription(
            launch_description_source=PythonLaunchDescriptionSource(
                os.path.join(go2_driver_pkg, "launch", "driver.launch.py"))
        ),
        Node(
            package="go2_tutorial_py",
            executable="go2_state_py",
            parameters=[
                {"threshold": LaunchConfiguration("threshold")},
                os.path.join(go2_tutorial_py_pkg, "params", "go2_state_params.yaml")
            ]
        )
    ])

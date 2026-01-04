from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, TimerAction
from launch.substitutions import LaunchConfiguration
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():

    livox_ros_driver2_pkg = get_package_share_directory("livox_ros_driver2")
    go2_twist_bridge_pkg = get_package_share_directory("go2_twist_bridge")

    return LaunchDescription(
        [
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        livox_ros_driver2_pkg, "launch_ROS2", "msg_MID360_launch.py"
                    )
                ),
            ),
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        go2_twist_bridge_pkg, "launch", "twist_bridge.launch.py"
                    )
                ),
            ),
        ]
    )

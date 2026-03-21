from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
from launch.substitutions import LaunchConfiguration
import os


def generate_launch_description():
    go2_avoid_pkg = get_package_share_directory("go2_avoid")
    enable_avoid = DeclareLaunchArgument(
        name="enable_avoid",
        default_value="false"
    )
    net_if = DeclareLaunchArgument(
        name="net_if",
        default_value=os.environ.get("UNITREE_NET_IF")
    )
    return LaunchDescription([
        enable_avoid,
        net_if,
        IncludeLaunchDescription(
            launch_description_source=PythonLaunchDescriptionSource(
                launch_file_path=os.path.join(go2_avoid_pkg, "launch", "go2_avoid.launch.py")
            ),
            launch_arguments={
                "go2_net_if": LaunchConfiguration("net_if"),
                "enable_avoid": LaunchConfiguration("enable_avoid")
            }.items()
        ),
        Node(
            package="go2_tutorial_py",
            executable="go2_ctrl_py"
        )
    ])

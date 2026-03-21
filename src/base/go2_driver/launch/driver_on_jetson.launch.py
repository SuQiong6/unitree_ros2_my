from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    # go2_driver包安装路径
    go2_driver_pkg = get_package_share_directory("go2_driver")
    # Mid360驱动包安装路径
    mid360_driver_pkg = get_package_share_directory("livox_ros_driver2")
    # go2_avoid包安装路径
    go2_avoid_pkg = get_package_share_directory("go2_avoid")
    # 避障启停开关
    enable_avoid = DeclareLaunchArgument(name="enable_avoid", default_value="false")
    # 网口配置
    net_if = DeclareLaunchArgument(
        name="net_if", default_value=os.environ.get("UNITREE_NET_IF")
    )

    return LaunchDescription(
        [
            enable_avoid,
            net_if,
            # 1. 启动/关闭Go2避障功能launch文件
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        go2_avoid_pkg, "launch", "go2_avoid.launch.py"
                    )
                ),
                launch_arguments={
                    "go2_net_if": LaunchConfiguration("net_if"),
                    "enable_avoid": LaunchConfiguration("enable_avoid"),
                }.items(),
            ),
            # 2. 速度消息桥接节点
            Node(package="go2_twist_bridge", executable="go2_twist_bridge"),
            # 3. 驱动发布节点
            Node(
                package="go2_driver",
                executable="driver",
                parameters=[
                    os.path.join(go2_driver_pkg, "params", "driver_params.yaml")
                ],
            ),
            # 4. Mid360激光雷达驱动launch文件
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        mid360_driver_pkg, "launch_ROS2", "msg_MID360_launch.py"
                    )
                ),
            ),
        ]
    )

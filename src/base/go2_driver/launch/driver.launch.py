"""
launch文件需要集成的功能：
    1. 机器人模型可视化；
    2. 速度消息桥接；
    3. 里程计消息发布、广播里程计坐标变换、发布关节状态信息。
"""

from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch.conditions import IfCondition
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    # go2_avoid包安装路径
    go2_avoid_pkg = get_package_share_directory("go2_avoid")
    # 避障启停开关
    enable_avoid = DeclareLaunchArgument(name="enable_avoid", default_value="false")
    # 网口配置
    net_if = DeclareLaunchArgument(
        name="net_if", default_value=os.environ.get("UNITREE_NET_IF")
    )
    # go2_description包安装路径
    go2_description_pkg = get_package_share_directory("go2_description")
    # go2_driver包安装路径
    go2_driver_pkg = get_package_share_directory("go2_driver")
    # Mid360驱动包安装路径
    mid360_driver_pkg = get_package_share_directory("livox_ros_driver2")
    # rviz2启动开关
    use_rviz = DeclareLaunchArgument(
        name="use_rviz",
        default_value="true",
        description="Whether to launch the rviz node",
    )

    return LaunchDescription(
        [
            enable_avoid,
            net_if,
            use_rviz,
            # 1. 启动机器人模型可视化launch文件
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        go2_description_pkg, "launch", "display.launch.py"
                    )
                ),
                # 机器人关节状态由driver节点发布，因此这里不需要joint_state_publisher节点
                launch_arguments={
                    "use_joint_state_publisher": "false",
                }.items(),
            ),
            # 2. 启动/关闭Go2避障功能launch文件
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
            # 3. rviz2节点，并指定rviz配置文件
            Node(
                package="rviz2",
                executable="rviz2",
                arguments=["-d", os.path.join(go2_driver_pkg, "rviz", "display.rviz")],
                condition=IfCondition(LaunchConfiguration("use_rviz")),
            ),
            # 4. 激光雷达坐标系映射节点
            Node(
                package="tf2_ros",
                executable="static_transform_publisher",
                arguments=["--frame-id", "radar", "--child-frame-id", "utlidar_lidar"],
            ),
            # 5. 速度消息桥接节点
            Node(package="go2_twist_bridge", executable="go2_twist_bridge"),
            # 6. 里程计消息发布节点
            Node(
                package="go2_driver",
                executable="driver",
                parameters=[
                    os.path.join(go2_driver_pkg, "params", "driver_params.yaml")
                ],
            ),
            # 7. Mid360激光雷达驱动launch文件
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        mid360_driver_pkg, "launch_ROS2", "rviz_MID360_launch.py"
                    )
                ),
            ),
            # 8. Mid360坐标系映射节点
            Node(
                package="tf2_ros",
                executable="static_transform_publisher",
                arguments=[
                    "--frame-id",
                    "base",
                    "--child-frame-id",
                    "livox_frame",
                    "--x",
                    "0.157",
                    "--y",
                    "0.0",
                    "--z",
                    "0.146",
                    "--roll",
                    "0.0",
                    "--pitch",
                    "0.20943951023931953",
                    "--yaw",
                    "0.0",
                ],
            ),
        ]
    )

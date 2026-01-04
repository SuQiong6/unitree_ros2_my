from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    # go2_description包安装路径
    # go2_description_pkg = get_package_share_directory("go2_description")
    # go2_driver包安装路径
    go2_driver_pkg = get_package_share_directory("go2_driver")
    # Mid360驱动包安装路径
    mid360_driver_pkg = get_package_share_directory("livox_ros_driver2")
    # go2_description包安装路径
    go2_description_pkg = get_package_share_directory("go2_description")

    return LaunchDescription(
        [
            # 1. 启动机器人模型可视化launch文件
            # IncludeLaunchDescription(
            #     launch_description_source=PythonLaunchDescriptionSource(
            #         launch_file_path=os.path.join(
            #             go2_description_pkg, "launch", "display.launch.py"
            #         )
            #     ),
            #     # 机器人关节状态由driver节点发布，因此这里不需要joint_state_publisher节点
            #     launch_arguments={
            #         "use_joint_state_publisher": "false",
            #     }.items(),
            # ),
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

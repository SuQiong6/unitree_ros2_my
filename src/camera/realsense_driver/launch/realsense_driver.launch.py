from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch.conditions import IfCondition
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    # realsense2_camera包安装路径
    realsense2_camera_pkg = get_package_share_directory("realsense2_camera")
    # realsense_driver包安装路径
    realsense_driver_pkg = get_package_share_directory("realsense_driver")
    # rviz2启动开关
    launch_rviz = DeclareLaunchArgument(
        "launch_rviz",
        default_value="true",
        description="Whether to launch the rviz2 node",
    )
    # d435i config配置路文件径
    d435i_config_file = DeclareLaunchArgument(
        "config_file",
        default_value=os.path.join(
            realsense_driver_pkg, "config", "D435i_config_jetson.yaml"
        ),
        description="Path to the D435i configuration file",
    )

    return LaunchDescription(
        [
            launch_rviz,
            d435i_config_file,
            # 1. 启动realsense驱动launch文件
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        realsense2_camera_pkg, "launch", "rs_launch.py"
                    )
                ),
                # 指定相机配置文件
                launch_arguments={
                    "config_file": LaunchConfiguration("config_file"),
                }.items(),
            ),
            # 2. rviz2节点，并指定rviz配置文件
            # Node(
            #     package="rviz2",
            #     executable="rviz2",
            #     arguments=[
            #         "-d",
            #         os.path.join(realsense_driver_pkg, "rviz", "display.rviz"),
            #     ],
            #     condition=IfCondition(LaunchConfiguration("launch_rviz")),
            # ),
        ]
    )

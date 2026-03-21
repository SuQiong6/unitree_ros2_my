from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

import os


def generate_launch_description():
    go2_driver_pkg = get_package_share_directory("go2_driver")
    go2_dualsense_feedback_pkg = get_package_share_directory("go2_dualsense_feedback")
    go2_driver = IncludeLaunchDescription(
        launch_description_source=PythonLaunchDescriptionSource(
            launch_file_path=os.path.join(go2_driver_pkg, "launch", "driver.launch.py")
        )
    )
    # 启动手柄监听节点
    joy_node = Node(
        package="joy",
        executable="joy_node",
    )
    # 启动Twist桥接Request节点
    go2_twist_node = Node(package="go2_twist_bridge", executable="go2_twist_bridge")
    # 启动手柄控制节点
    go2_dualsense_node = Node(package="go2_dualsense", executable="control_feedback")
    # 启动手柄扳机反馈节点
    go2_dualsense_feedback_node = Node(
        package="go2_dualsense_feedback",
        executable="foot_feedback",
        # parameters=[os.path.join(go2_dualsense_feedback_pkg, "params", "foot_feedback_params.yaml")]
    )
    return LaunchDescription(
        [
            go2_driver,
            joy_node,
            go2_twist_node,
            go2_dualsense_node,
            go2_dualsense_feedback_node,
        ]
    )

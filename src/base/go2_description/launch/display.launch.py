from ament_index_python import get_package_share_directory
from launch import LaunchDescription
from launch.conditions import IfCondition
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch.substitutions import Command, LaunchConfiguration
import os
from launch.actions import DeclareLaunchArgument


def generate_launch_description():
    go2_description_pkg = get_package_share_directory("go2_description")
    use_joint_state_publisher = DeclareLaunchArgument(
        name="use_joint_state_publisher",
        default_value="true",
        description="Whether to launch the joint state publisher node"
    )
    model = DeclareLaunchArgument(
        name="urdf_path",
        default_value=os.path.join(go2_description_pkg, "urdf", "go2_description.urdf")
    )
    robot_desc = ParameterValue(Command(["xacro ", LaunchConfiguration("urdf_path")]))
    robot_state_publisher = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{"robot_description": robot_desc}]
    )

    # 发布关节状态，use_joint_state_publisher为true时启动虚拟关节状态发布器，false时订阅真实机器人发布的数据
    joint_state_publisher = Node(
        package="joint_state_publisher",
        executable="joint_state_publisher",
        condition=IfCondition(LaunchConfiguration("use_joint_state_publisher"))
    )
    return LaunchDescription([
        model,
        use_joint_state_publisher,
        robot_state_publisher,
        joint_state_publisher
    ])

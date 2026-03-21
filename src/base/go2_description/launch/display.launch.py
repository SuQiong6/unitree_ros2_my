from ament_index_python import get_package_share_directory
from launch import LaunchDescription
from launch.conditions import IfCondition
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch.substitutions import Command, LaunchConfiguration
import os
from launch.actions import DeclareLaunchArgument


def generate_launch_description():
    # 获取go2_description包的路径
    go2_description_pkg = get_package_share_directory("go2_description")
    # 声明是否启动joint_state_publisher节点参数
    use_joint_state_publisher = DeclareLaunchArgument(
        name="use_joint_state_publisher",
        default_value="true",
        description="Whether to launch the joint state publisher node"
    )
    # 声明机器人urdf文件路径参数
    model = DeclareLaunchArgument(
        name="urdf_path",
        default_value=os.path.join(go2_description_pkg, "urdf", "go2_description.urdf")
    )
    # 使用xacro读取urdf文件中的机器人描述文本，并赋值给robot_desc
    robot_desc = ParameterValue(Command(["xacro ", LaunchConfiguration("urdf_path")]))
    # 1. 定义发布机器人urdf文件节点，调用ROS2包'robot_state_publisher'发布
    robot_state_publisher = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{"robot_description": robot_desc}]
    )

    # 2. 定义发布关节状态节点，调用ROS2包'joint_state_publisher'发布，use_joint_state_publisher为true时启动，false时不启动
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

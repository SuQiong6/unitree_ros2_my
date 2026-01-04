from launch import LaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.actions import (
    IncludeLaunchDescription,
    DeclareLaunchArgument,
    ExecuteProcess,
)
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
from launch.substitutions import LaunchConfiguration, TextSubstitution, Command
from launch.conditions import IfCondition
from launch_ros.parameter_descriptions import ParameterValue

import os


def generate_launch_description():
    go2_driver_pkg = get_package_share_directory("go2_driver")
    # 包含驱动
    # go2_driver = IncludeLaunchDescription(
    #     launch_description_source=PythonLaunchDescriptionSource(
    #         launch_file_path=os.path.join(
    #             go2_driver_pkg, "launch", "driver_on_pc.launch.py"
    #         )
    #     ),
    #     launch_arguments={
    #         "use_rviz": "true",
    #     }.items(),
    # )
    # localizer包安装路径
    localizer_pkg = get_package_share_directory("localizer")
    # go2_description包安装路径
    go2_description_pkg = get_package_share_directory("go2_description")
    # 声明机器人urdf文件路径参数
    model = DeclareLaunchArgument(
        name="urdf_path",
        default_value=os.path.join(go2_description_pkg, "urdf", "go2_description.urdf"),
    )
    # 使用xacro读取urdf文件中的机器人描述文本，并赋值给robot_desc
    robot_desc = ParameterValue(Command(["xacro ", LaunchConfiguration("urdf_path")]))
    # 定义发布机器人urdf文件节点，调用ROS2包'robot_state_publisher'发布
    robot_state_publisher = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{"robot_description": robot_desc}],
    )
    # go2_localizer包安装路径
    go2_localizer_pkg = get_package_share_directory("go2_localizer")
    # localizer配置
    pcd_path = LaunchConfiguration("pcd_path")
    x = LaunchConfiguration("x")
    y = LaunchConfiguration("y")
    z = LaunchConfiguration("z")
    roll = LaunchConfiguration("roll")
    pitch = LaunchConfiguration("pitch")
    yaw = LaunchConfiguration("yaw")
    check_code = LaunchConfiguration("check_code")
    declare_servcie_args = [
        DeclareLaunchArgument(
            "pcd_path",
            default_value=TextSubstitution(
                text=os.path.join(go2_localizer_pkg, "map", "map.pcd")
            ),
            description="PCD map path for localizer",
        ),
        DeclareLaunchArgument("x", default_value="0.0"),
        DeclareLaunchArgument("y", default_value="0.0"),
        DeclareLaunchArgument("z", default_value="0.0"),
        DeclareLaunchArgument("roll", default_value="0.0"),
        DeclareLaunchArgument("pitch", default_value="0.0"),
        DeclareLaunchArgument("yaw", default_value="0.0"),
    ]
    # localizer重定位服务调用命令
    relocalize_cmd = ExecuteProcess(
        cmd=[
            "ros2",
            "service",
            "call",
            "/localizer/relocalize",
            "interface/srv/Relocalize",
            [
                "{",
                '"pcd_path": "',
                pcd_path,
                '", ',
                '"x": ',
                x,
                ", ",
                '"y": ',
                y,
                ", ",
                '"z": ',
                z,
                ", ",
                '"roll": ',
                roll,
                ", ",
                '"pitch": ',
                pitch,
                ", ",
                '"yaw": ',
                yaw,
                "}",
            ],
        ],
        output="screen",
    )
    # localizer重定位检查
    declare_check_args = [
        DeclareLaunchArgument("check_code", default_value="0"),
    ]
    # localizer重定位检查调用命令
    check_relocalize_cmd = ExecuteProcess(
        cmd=[
            "ros2",
            "service",
            "call",
            "/localizer/relocalize_check",
            "interface/srv/IsValid",
            ["{", '"code": ', check_code, "}"],
        ]
    )
    return LaunchDescription(
        [
            # go2_driver,
            model,
            # localizer重定位launch文件
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        localizer_pkg, "launch", "localizer_launch.py"
                    )
                ),
            ),
            *declare_servcie_args,
            relocalize_cmd,
            *declare_check_args,
            check_relocalize_cmd,
            Node(
                package="basefootprint",
                executable="base_footprint_publisher",
            ),
            robot_state_publisher,
            # rviz2节点，并指定rviz配置文件
            Node(
                package="rviz2",
                executable="rviz2",
                arguments=["-d", os.path.join(go2_driver_pkg, "rviz", "display.rviz")],
                condition=IfCondition(LaunchConfiguration("use_rviz")),
            ),
        ]
    )

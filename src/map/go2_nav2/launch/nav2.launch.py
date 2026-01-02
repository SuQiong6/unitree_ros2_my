from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, TimerAction, ExecuteProcess
from launch.substitutions import LaunchConfiguration, TextSubstitution
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():

    nav2_pkg = get_package_share_directory("go2_nav2")
    # nav2_bringup_dir = get_package_share_directory("nav2_bringup")
    # 包含go2_localizer的launch文件
    go2_localizer_pkg = get_package_share_directory("go2_localizer")
    # nav2配置
    map_yaml = LaunchConfiguration("map")
    params_file = LaunchConfiguration("params")
    # nav2
    # bringup = IncludeLaunchDescription(
    #     launch_description_source=PythonLaunchDescriptionSource(
    #         launch_file_path=os.path.join(
    #             nav2_bringup_dir, "launch", "bringup_launch.py"
    #         )
    #     ),
    #     launch_arguments={
    #         "map": map_yaml,
    #         "use_sim_time": "false",
    #         "params_file": params_file,
    #         "autostart": "true",
    #     }.items(),
    # )
    bringup = ExecuteProcess(
        cmd=[
            "taskset",
            "-c",
            "5-6",
            "ros2",
            "launch",
            "nav2_bringup",
            "bringup_launch.py",
            TextSubstitution(text="map:="),
            map_yaml,
            TextSubstitution(text="use_sim_time:=false"),
            TextSubstitution(text="params_file:="),
            params_file,
            TextSubstitution(text="autostart:=true"),
        ],
        output="screen",
    )

    return LaunchDescription(
        [
            # localizer重定位launch文件
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        go2_localizer_pkg, "launch", "go2_localizer.launch.py"
                    )
                ),
            ),
            DeclareLaunchArgument(
                "map",
                default_value=os.path.join(nav2_pkg, "map", "map.yaml"),
                description="Full path to map yaml",
            ),
            DeclareLaunchArgument(
                "params",
                default_value=os.path.join(nav2_pkg, "params", "nav2_params.yaml"),
                description="Full path to nav2 params file",
            ),
            # IncludeLaunchDescription(
            #     launch_description_source=PythonLaunchDescriptionSource(
            #         launch_file_path=os.path.join(
            #             nav2_bringup_dir, "launch", "bringup_launch.py"
            #         )
            #     ),
            #     launch_arguments={
            #         "map": map_yaml,
            #         "use_sim_time": "false",
            #         "params_file": params_file,
            #         "autostart": "true",
            #     }.items(),
            # ),
            TimerAction(period=10.0, actions=[bringup]),
        ]
    )

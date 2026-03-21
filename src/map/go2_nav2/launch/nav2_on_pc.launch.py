from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, TimerAction
from launch.substitutions import LaunchConfiguration
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():

    nav2_pkg = get_package_share_directory("go2_nav2")
    nav2_bringup_dir = get_package_share_directory("nav2_bringup")
    go2_localizer_pkg = get_package_share_directory("go2_localizer")
    map_yaml = LaunchConfiguration("map")
    params_file = LaunchConfiguration("params")
    bringup = IncludeLaunchDescription(
        launch_description_source=PythonLaunchDescriptionSource(
            launch_file_path=os.path.join(
                nav2_bringup_dir, "launch", "bringup_launch.py"
            )
        ),
        launch_arguments={
            "map": map_yaml,
            "use_sim_time": "false",
            "params_file": params_file,
            "autostart": "true",
        }.items(),
    )

    return LaunchDescription(
        [
            IncludeLaunchDescription(
                launch_description_source=PythonLaunchDescriptionSource(
                    launch_file_path=os.path.join(
                        go2_localizer_pkg, "launch", "go2_localizer_on_pc.launch.py"
                    )
                ),
            ),
            DeclareLaunchArgument(
                "map",
                default_value=os.path.join(nav2_pkg, "map", "map_clear.yaml"),
                description="Full path to map yaml",
            ),
            DeclareLaunchArgument(
                "params",
                default_value=os.path.join(
                    nav2_pkg, "params", "nav2_clear_map_params_on_pc.yaml"
                    # nav2_pkg, "params", "nav2_params_on_pc.yaml"
                ),
                description="Full path to nav2 params file",
            ),
            TimerAction(period=10.0, actions=[bringup]),
        ]
    )

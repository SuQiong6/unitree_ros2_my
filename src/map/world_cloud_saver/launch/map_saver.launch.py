from launch import LaunchDescription
from launch.actions import ExecuteProcess
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
import os, time


def generate_launch_description():
    # mid360_driver_pkg = get_package_share_directory("livox_ros_driver2")
    pgo_pkg = get_package_share_directory("pgo")
    pgo = IncludeLaunchDescription(
        launch_description_source=PythonLaunchDescriptionSource(
            launch_file_path=os.path.join(pgo_pkg, "launch", "pgo_launch.py")
        )
    )
    bag_name = os.path.join(os.environ["HOME"], "map", f"run_{int(time.time())}")
    bag_record = ExecuteProcess(
        cmd=[
            "ros2",
            "bag",
            "record",
            "-o",
            bag_name,
            "/livox/imu",
            "/livox/lidar",
        ],
        output="screen",
    )

    return LaunchDescription(
        [
            # IncludeLaunchDescription(
            #     launch_description_source=PythonLaunchDescriptionSource(
            #         launch_file_path=os.path.join(
            #             mid360_driver_pkg, "launch_ROS2", "msg_MID360_launch.py"
            #         )
            #     ),
            # ),
            pgo,
            bag_record,
        ]
    )

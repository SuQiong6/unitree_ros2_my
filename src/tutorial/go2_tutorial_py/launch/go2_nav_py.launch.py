from launch import LaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription
from ament_index_python.packages import get_package_share_directory

import os


def generate_launch_description():
    go2_driver_pkg = get_package_share_directory("go2_driver")
    go2_tutorial_py_pkg = get_package_share_directory("go2_tutorial_py")
    # 包含驱动
    go2_driver = IncludeLaunchDescription(
        launch_description_source=PythonLaunchDescriptionSource(
            launch_file_path=os.path.join(go2_driver_pkg, "launch", "driver.launch.py")
        )
    )
    # 包含导航服务端
    go2_nav_server = Node(
        package="go2_tutorial_py",
        executable="go2_nav_server_py",
        parameters=[
            os.path.join(go2_tutorial_py_pkg, "params", "go2_nav_server_py_params.yaml")
        ],
    )
    # 包含导航客户端
    go2_nav_client = Node(
        package="go2_tutorial_py",
        executable="go2_nav_client_py",
        parameters=[
            os.path.join(go2_tutorial_py_pkg, "params", "go2_nav_client_py_params.yaml")
        ],
    )
    return LaunchDescription(
        [
            go2_driver,
            go2_nav_server,
            go2_nav_client,
        ]
    )

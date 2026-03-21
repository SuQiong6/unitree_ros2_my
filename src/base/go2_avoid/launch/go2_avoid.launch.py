import os
from launch import LaunchDescription
from launch.actions import ExecuteProcess, DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from ament_index_python.packages import get_package_prefix


def generate_launch_description():
    go2_avoid_pkg = get_package_prefix("go2_avoid")
    sdk_exe = os.path.join(go2_avoid_pkg, "lib", "go2_avoid", "go2_avoid_sdk")
    go2_net_if_arg = DeclareLaunchArgument(
        name="go2_net_if",
        default_value=os.environ.get("UNITREE_NET_IF"),
        description="UnitRee Net interface definition"
    )
    enable_avoid_arg = DeclareLaunchArgument(
        "enable_avoid",
        default_value="false",
        description="Enable obstacle avoidance (true/false)"
    )
    switch_avoid = ExecuteProcess(
        cmd=[sdk_exe, LaunchConfiguration("enable_avoid"), LaunchConfiguration("go2_net_if")],
        output="screen"  # 将std::cout重定向到屏幕，从而输出日志信息
    )
    return LaunchDescription([
        go2_net_if_arg,
        enable_avoid_arg,
        switch_avoid
    ])

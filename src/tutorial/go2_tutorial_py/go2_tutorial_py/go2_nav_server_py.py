import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, CancelResponse, GoalResponse
from geometry_msgs.msg import Point
from nav_msgs.msg import Odometry
from go2_tutorial_inter.action import Nav
from geometry_msgs.msg import Pose
from .sport_model import ROBOT_SPORT_API_IDS


class Go2NavServer(rclpy.node.Node):
    def _init__(self):
        super().__init__("go2_nav_server_py")
        self.get_logger().info("Navigation Action Server Start!")


def main():
    rclpy.init()
    rclpy.spin(Go2NavServer())
    rclpy.shutdown()


if __name__ == "__main__":
    main()

import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from geometry_msgs.msg import Pose
from go2_tutorial_inter.action import Nav


class Go2NavClient(Node):
    def __init__(self):
        super().__init__("go2_nav_client")
        self.get_logger().info("Navigation Action Client Start!")


def main():
    rclpy.init()
    rclpy.spin(Go2NavClient())
    rclpy.shutdown()


if __name__ == "__main__":
    main()

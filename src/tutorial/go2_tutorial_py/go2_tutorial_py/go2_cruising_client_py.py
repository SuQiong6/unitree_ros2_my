import rclpy
from rclpy.node import Node
from geometry_msgs.msg import point
from go2_tutorial_inter.srv import cruising


class Go2CruisingClient(Node):
    def __init__(self):
        super().__init__("go2_cruising_client_py")


def main():
    rclpy.init()


if __name__ == '__main__':
    main()

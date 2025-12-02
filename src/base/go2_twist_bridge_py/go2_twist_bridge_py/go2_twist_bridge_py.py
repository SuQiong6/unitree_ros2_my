import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from unitree_api.msg import Request
import json
from .sport_model import ROBOT_SPORT_API_IDS


def main():
    print('Hi from go2_twist_bridge_py.')


if __name__ == '__main__':
    main()

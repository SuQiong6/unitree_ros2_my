"""
    需求：订阅Twist消息，并转换为Go2所需的Request消息以控制Go2运动
    实现：
        1. 创建一个Request消息的发布对象；
        2. 创建一个Twist消息的订阅对象；
        3. 在回调函数中实现消息的转换以及发布。
"""

import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from unitree_api.msg import Request
import json
from .sport_model import ROBOT_SPORT_API_IDS


class TwistBridge(Node):
    def __init__(self):
        super().__init__('twist_bridge')
        # 1. 创建一个Request的发布对象
        self.request_pub = self.create_publisher(Request, '/api/sport/request', 10)
        # 2. 创建Twist订阅对象
        self.twist_sub = self.create_subscription(Twist, 'cmd_vel', self.twist_cb, 10)

    def twist_cb(self, twist: Twist) -> None:
        # 3. 在回调函数中实现消息类型的转换并发布
        request = Request()
        # 获取速度
        x = twist.linear.x
        y = twist.linear.y
        z = twist.angular.z
        api_id = ROBOT_SPORT_API_IDS["BALANCESTAND"]
        if (x, y, z) != (0, 0, 0):
            # 设置api_id为移动
            api_id = ROBOT_SPORT_API_IDS["MOVE"]
            # 设置参数 --- 组织一个字符串样式的速度指令
            js = {"x": x, "y": y, "z": z}
            request.parameter = json.dumps(js)
        request.header.identity.api_id = api_id
        # 发布消息
        self.request_pub.publish(request)
        return None


def main():
    # 1. 初始化ROS2客户端
    rclpy.init()
    # 2. 调用spin函数，并传入节点对象指针
    rclpy.spin(TwistBridge())
    # 3. 资源释放
    rclpy.shutdown()
    return 0


if __name__ == '__main__':
    main()

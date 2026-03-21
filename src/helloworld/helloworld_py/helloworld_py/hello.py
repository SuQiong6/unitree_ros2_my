"""
    需求：编写一个程序，控制Go2打招呼。
    流程：
        1. 创建发布对象；
        2. 创建定时器；
        3. 定时器中，调用发布对象发布速度指令。
"""

import rclpy
from rclpy.node import Node
from unitree_api.msg import Request


class HelloWorldPy(Node):
    def __init__(self):
        super().__init__("helloworld_py")
        # 创建发布对象
        self.pub = self.create_publisher(Request, "/api/sport/request", 10)
        # 创建定时器
        self.timer = self.create_timer(1.0, self.on_timer)

    def on_timer(self):
        # 在定时器中，调用发布对象发布速度指令
        request = Request()
        request.header.identity.api_id = 1016
        self.pub.publish(request)


def main():
    rclpy.init()
    rclpy.spin(HelloWorldPy())
    rclpy.shutdown()


if __name__ == '__main__':
    main()

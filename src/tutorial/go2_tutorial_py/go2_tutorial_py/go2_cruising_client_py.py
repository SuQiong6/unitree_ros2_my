import rclpy
from rclpy.node import Node
from rclpy.logging import get_logger
from go2_tutorial_inter.srv import Cruising
import sys


class Go2CruisingClient(Node):
    def __init__(self):
        super().__init__("go2_cruising_client_py")
        self.get_logger().info("Go2 Cruising Client node started!")
        self.cru_client_ = self.create_client(Cruising, "cruising_py")

    # 连接服务器
    def connect_server(self) -> bool:
        while not self.cru_client_.wait_for_service(1.0):
            if not rclpy.ok():
                self.get_logger().error("Connecting to server filed!")
                return False
            self.get_logger().info("Connecting to server...")
        self.get_logger().info("Successfully connected to server!")
        return True

    # 发送请求并响应结果
    def send_request(self, flag: int) -> rclpy.Future:
        # 创建请求对象
        request = Cruising.Request()
        # 组织请求数据
        request.flag = flag
        # 异步发送请求
        return self.cru_client_.call_async(request)


def main():
    # 判断数据是否合法
    if len(sys.argv) != 2:
        get_logger("rclpy").error("Please provide one integer type flag data!")
        return 1
    if not sys.argv[1].isdigit():
        get_logger("rclpy").error("Please provide one integer type flag data!")
        return 1
    # 初始化ROS2客户端节点
    rclpy.init()
    # 创建节点
    client = Go2CruisingClient()
    # 连接服务端
    if not client.connect_server():
        return 1
    # 连接成功后向服务端发送数据
    response_future = client.send_request(int(sys.argv[1]))
    # 处理响应结果
    rclpy.spin_until_future_complete(client, response_future)
    if response_future.done():
        get_logger("rclpy").info("Response success!")
        # 获取响应数据
        response = response_future.result()
        get_logger("rclpy").info(
            "Robot Location: (%.2f, %.2f)" % (response.point.x, response.point.y)
        )
    else:
        get_logger("rclpy").error("Response failed!")
    # 释放资源
    rclpy.shutdown()
    return 0


if __name__ == "__main__":
    main()

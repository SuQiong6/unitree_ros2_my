import rclpy
from rclpy.node import Node
from std_msgs.msg import String


class Go2_Speaker(Node):
    def __init__(self):
        super().__init__("go2_speaker")
        self.req_pub_ = self.create_publisher(String, "/audiohub/player/state", 10)
        self.timer_ = self.create_timer(20, self.on_timer)

    def on_timer(self):
        str = String()
        str.data = "你好, 我是Go2机器人"
        self.req_pub_.publish(str)


def main():
    rclpy.init()
    rclpy.spin(Go2_Speaker())
    rclpy.shutdown()


if __name__ == "__main__":
    main()

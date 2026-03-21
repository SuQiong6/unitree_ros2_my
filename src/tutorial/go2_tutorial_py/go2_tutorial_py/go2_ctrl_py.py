import rclpy
from rclpy.node import Node
from unitree_api.msg import Request
from .sport_model import ROBOT_SPORT_API_IDS
import json


class Go2Ctrl(Node):
    def __init__(self):
        super().__init__("go2_ctrl_py")
        self.declare_parameter("sport_api_id", ROBOT_SPORT_API_IDS["BALANCESTAND"])
        self.declare_parameter("vx", 0.0)
        self.declare_parameter("vy", 0.0)
        self.declare_parameter("vz", 0.0)
        self.req_pub_ = self.create_publisher(Request, "/api/sport/request", 10)
        self.timer_ = self.create_timer(0.1, self.on_timer)

    def on_timer(self):
        request = Request()
        api_id = self.get_parameter("sport_api_id").value
        request.header.identity.api_id = api_id
        if api_id == ROBOT_SPORT_API_IDS["MOVE"]:
            js = {
                "x": self.get_parameter("vx").value,
                "y": self.get_parameter("vy").value,
                "z": self.get_parameter("vz").value
            }
            request.parameter = json.dumps(js)
            self.req_pub_.publish(request)


def main():
    rclpy.init()
    rclpy.spin(Go2Ctrl())
    rclpy.shutdown()


if __name__ == '__main__':
    main()

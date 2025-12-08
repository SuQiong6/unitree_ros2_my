import rclpy
from rclpy.node import Node
from rclpy.parameter import Parameter
from rclpy.parameter_client import AsyncParametersClient
from rclpy.duration import Duration
from geometry_msgs.msg import Point
from nav_msgs.msg import Odometry
from go2_tutorial_inter.srv import Cruising, Cruising_Request, Cruising_Response
from .sport_model import ROBOT_SPORT_API_IDS


class Go2CruisingServer(Node):
    def __init__(self):
        super().__init__("go2_cruising_server_py")
        self.get_logger().info("Go2 Cruising Server node started!")
        self.declare_parameter("vx", .3)
        self.declare_parameter("vy", .0)
        self.declare_parameter("vz", .5)
        self.current_point_ = Point()
        self.cru_srv_ = self.create_service(Cruising, "cruising", self.cru_cb, 10)
        self.odom_sub_ = self.create_subscription(Odometry, "odom", self.odom_cb, 10)
        self.param_client_ = AsyncParametersClient(self, "go2_ctrl_py")
        while not self.param_client_.wait_for_service(timeout_sec=1.0):
            if not rclpy.ok():
                return
            self.get_logger().info("Server connecting...")
        self.get_logger().info("Successfully connected to parameter server!")

    def cru_cb(self, request: Cruising_Request, response: Cruising_Response) -> None:
        flag = request.flag
        api_id = ROBOT_SPORT_API_IDS["BALANCESTAND"]
        if flag != 0:
            self.get_logger().info("Start Cruising...")
            api_id = ROBOT_SPORT_API_IDS["MOVE"]
        else:
            self.get_logger().info("Stop Cruising!")
            api_id = ROBOT_SPORT_API_IDS["STOPMOVE"]
        self.param_client_.set_parameters({
            rclpy.Parameter("sport_api_id", api_id),
            self.get_parameter("vx"),
            self.get_parameter("vy"),
            self.get_parameter("vz")
        })
        response.point = self.current_point_

    def odom_cb(self, odom: Odometry) -> None:
        self.current_point_ = odom.pose.pose.position


def main():
    rclpy.init()
    rclpy.spin(Go2CruisingServer())
    rclpy.shutdown()


if __name__ == '__main__':
    main()

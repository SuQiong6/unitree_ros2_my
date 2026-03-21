import rclpy
from rclpy.node import Node
from rcl_interfaces.srv import SetParameters
from rcl_interfaces.msg import Parameter, ParameterValue, ParameterType
from geometry_msgs.msg import Point
from nav_msgs.msg import Odometry
from go2_tutorial_inter.srv import Cruising
from .sport_model import ROBOT_SPORT_API_IDS


class Go2CruisingServer(Node):
    def __init__(self):
        super().__init__("go2_cruising_server_py")
        self.get_logger().info("Go2 Cruising Server node started!")
        self.declare_parameter("vx", 0.0)
        self.declare_parameter("vy", 0.0)
        self.declare_parameter("vz", 0.0)
        self.current_point_ = Point()
        self.cru_srv_ = self.create_service(Cruising, "cruising_py", self.cru_cb)
        self.odom_sub_ = self.create_subscription(Odometry, "odom", self.odom_cb, 10)
        self.param_client_ = self.create_client(
            SetParameters, "/go2_ctrl_py/set_parameters"
        )
        while not self.param_client_.wait_for_service(timeout_sec=1.0):
            if not rclpy.ok():
                return
            self.get_logger().info("Parameter Server connecting...")
        self.get_logger().info("Successfully connected to parameter server!")

    def cru_cb(
        self, request: Cruising.Request, response: Cruising.Response
    ) -> Cruising.Response:
        flag = request.flag
        api_id = ROBOT_SPORT_API_IDS["STOPMOVE"]
        if flag != 0:
            self.get_logger().info("Start Cruising...")
            api_id = ROBOT_SPORT_API_IDS["MOVE"]
        else:
            self.get_logger().info("Stop Cruising!")
            api_id = ROBOT_SPORT_API_IDS["STOPMOVE"]
        # 构造参数
        p_api = Parameter(
            name="sport_api_id",
            value=ParameterValue(
                type=ParameterType.PARAMETER_INTEGER, integer_value=api_id
            ),
        )
        p_vx = Parameter(
            name="vx",
            value=ParameterValue(
                type=ParameterType.PARAMETER_DOUBLE,
                double_value=self.get_parameter("vx").value,
            ),
        )
        p_vy = Parameter(
            name="vy",
            value=ParameterValue(
                type=ParameterType.PARAMETER_DOUBLE,
                double_value=self.get_parameter("vy").value,
            ),
        )
        p_vz = Parameter(
            name="vz",
            value=ParameterValue(
                type=ParameterType.PARAMETER_DOUBLE,
                double_value=self.get_parameter("vz").value,
            ),
        )
        # 设置参数
        req = SetParameters.Request()
        req.parameters = [p_api, p_vx, p_vy, p_vz]
        # 异步发送请求
        self.param_client_.call_async(req)
        # 产生响应
        response.point = self.current_point_
        return response

    def odom_cb(self, odom: Odometry) -> None:
        self.current_point_ = odom.pose.pose.position


def main():
    rclpy.init()
    rclpy.spin(Go2CruisingServer())
    rclpy.shutdown()


if __name__ == "__main__":
    main()

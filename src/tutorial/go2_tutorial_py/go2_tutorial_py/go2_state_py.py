import rclpy
import math
from rclpy.node import Node
from nav_msgs.msg import Odometry


class Go2State(Node):
    def __init__(self):
        super().__init__("go2_state_py")
        self.last_x_ = 0.0
        self.last_y_ = 0.0
        self.last_msg_ = True
        self.declare_parameter("threshold", 0.5)
        self.threshold_ = self.get_parameter("threshold").value
        self.odom_sub_ = self.create_subscription(Odometry, "odom", self.odom_cb, 10)

    def odom_cb(self, odom: Odometry) -> None:
        x, y = odom.pose.pose.position.x, odom.pose.pose.position.y
        if self.last_msg_:
            self.last_x_ = x
            self.last_y_ = y
            self.last_msg_ = False
            return None
        x_diff = x - self.last_x_
        y_diff = y - self.last_y_
        if math.sqrt(x_diff**2 + y_diff**2) >= self.threshold_:
            self.get_logger().info("Location: (%.2f, %.2f)" % (x, y))
            self.last_x_ = x
            self.last_y_ = y
            self.last_msg_ = True
        return None


def main():
    rclpy.init()
    rclpy.spin(Go2State())
    rclpy.shutdown()


if __name__ == "__main__":
    main()

import rclpy
from rclpy.task import Future
from rclpy.node import Node
from rclpy.action import ActionClient, client
from rcl_interfaces.msg import ParameterEvent
from action_msgs.msg import GoalStatus
from geometry_msgs.msg import Pose
from nav_msgs.msg import Odometry
from go2_tutorial_inter.action import Nav
from .math_compute import Math_compute


class Go2NavClient(Node):
    def __init__(self):
        super().__init__("go2_nav_client")
        self.get_logger().info("Navigation Action Client Start!")
        self.declare_parameter("goal_x", 0.0)
        self.declare_parameter("goal_y", 0.0)
        self.declare_parameter("goal_yaw", 0.0)
        self.declare_parameter("start_move", False)
        self.goal_yaw_ = 0.0
        self.goal_x_modified_ = False
        self.goal_y_modified_ = False
        self.goal_yaw_modified_ = False
        self.current_pose_ = Pose()
        self.moving_ = False
        self.param_event_sub_ = self.create_subscription(
            ParameterEvent, "/parameter_events", self.param_event_callback, 10
        )
        self.timer_ = self.create_timer(0.1, self.on_timer)
        self.action_client_ = ActionClient(self, Nav, "/nav")
        self.odom_sub_ = self.create_subscription(Odometry, "odom", self.odom_cb, 10)

    def param_event_callback(self, event: ParameterEvent) -> None:
        if event.node != self.get_fully_qualified_name():
            return None
        for p in event.changed_parameters:
            param_name = p.name
            if param_name == "goal_x":
                v = p.value.double_value
                self.get_logger().info(f"Parameter goal_x changed to {v}")
                self.goal_x_modified_ = True
            elif param_name == "goal_y":
                v = p.value.double_value
                self.get_logger().info(f"Parameter goal_y changed to {v}")
                self.goal_y_modified_ = True
            elif param_name == "goal_yaw":
                v = p.value.double_value
                self.get_logger().info(f"Parameter goal_yaw changed to {v}")
                self.goal_yaw_modified_ = True
        return None

    def reset(self) -> None:
        self.goal_x_modified_ = False
        self.goal_y_modified_ = False
        self.goal_yaw_modified_ = False
        self.moving_ = False
        return None

    def isSetGoal(self) -> bool:
        if not self.get_parameter("start_move").value:
            return False
        if self.moving_:
            return False
        if not (
            self.goal_x_modified_ or self.goal_y_modified_ or self.goal_yaw_modified_
        ):
            return False
        return True

    def connect_server(self) -> bool:
        while not self.action_client_.wait_for_server(timeout_sec=1.0):
            if not rclpy.ok():
                self.get_logger().info(
                    "Interrupted while waiting for the action server. Existing."
                )
                return False
            self.get_logger().info("Action server connecting...")
        return True

    def send_request(self):
        roll, pitch, _ = Math_compute.euler_from_quaternion(
            self.current_pose_.orientation.x,
            self.current_pose_.orientation.y,
            self.current_pose_.orientation.z,
            self.current_pose_.orientation.w,
        )
        yaw = self.get_parameter("goal_yaw").value
        q = Math_compute.quaternion_from_euler(roll, pitch, yaw)
        goal = Nav.Goal()
        goal.goal.position.x = self.get_parameter("goal_x").value
        goal.goal.position.y = self.get_parameter("goal_y").value
        goal.goal.orientation = q
        future: Future = self.action_client_.send_goal_async(goal, self.feedback_cb)
        future.add_done_callback(self.goal_response_callback)
        return None

    def goal_response_callback(self, future: Future):
        goal_handle: client.ClientGoalHandle = future.result()
        if goal_handle.accepted:
            self.get_logger().info("Goal accepted by server, waiting for result")
            result: Future = goal_handle.get_result_async()
            result.add_done_callback(self.result_callback)
        else:
            self.get_logger().error("Goal rejected by server")

    def feedback_cb(self, feedback) -> None:
        fb: Nav.Feedback = feedback.feedback
        self.get_logger().info(
            "Remaining distance = %.2f, yaw_err = %.2f"
            % (fb.remaining_distance, fb.remaining_yaw_error)
        )
        return None

    def result_callback(self, future: Future) -> None:
        self.get_logger
        try:
            res: Nav.Result = future.result()
        except Exception as e:
            self.get_logger().error(f"get_result failed: {e}")
        status = res.status
        result: Nav.Result = res.result
        if status == GoalStatus.STATUS_SUCCEEDED:
            _, _, yaw = Math_compute.euler_from_quaternion(
                result.final_pos.orientation.x,
                result.final_pos.orientation.y,
                result.final_pos.orientation.z,
                result.final_pos.orientation.w,
            )
            self.get_logger().info(
                "Final Pose: (x: %.2f, y: %.2f, yaw: %.2f)"
                % (result.final_pos.position.x, result.final_pos.position.y, yaw)
            )
            self.reset()
        elif status == GoalStatus.STATUS_CANCELED:
            self.get_logger().warn("Goal was canceled")
        else:
            self.get_logger().error("Goal failed with status: %d" % status)
        return None

    def on_timer(self) -> None:
        if not self.isSetGoal():
            return None
        self.send_request()
        self.moving_ = True
        return None

    def odom_cb(self, msg: Odometry) -> None:
        self.current_pose_ = msg.pose.pose
        return None

    def __del__(self):
        self.get_logger().info("Navigation Action Client Stop!")
        self.action_client_.destroy()


def main():
    rclpy.init()
    nav_client = Go2NavClient()
    if not nav_client.connect_server():
        Node.get_logger("rclpy").error("Failed to connect to server!")
        return 1
    rclpy.spin(nav_client)
    rclpy.shutdown()


if __name__ == "__main__":
    main()

from __future__ import annotations
import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer
from rclpy.action.server import ServerGoalHandle, CancelResponse, GoalResponse
from rclpy.executors import MultiThreadedExecutor
from rcl_interfaces.srv import SetParameters
from rcl_interfaces.msg import Parameter, ParameterValue, ParameterType
from geometry_msgs.msg import Point, Twist, Quaternion
from nav_msgs.msg import Odometry
from go2_tutorial_inter.action import Nav
from unitree_api.msg import Request
from array import array
from .pid import PID
from .math_compute import Math_compute


class Go2NavServer(Node):
    def _init__(self):
        super().__init__("go2_nav_server_py")
        self.get_logger().info("Navigation Action Server Start!")
        self.declare_parameter("vx_init", 0.0)
        self.declare_parameter("vy_init", 0.0)
        self.declare_parameter("vyaw_init", 0.0)
        self.declare_parameter("max_x", 20.0)
        self.decalre_parameter("max_y", 20.0)
        self.declare_parameter("max_z", 5.0)
        self.declare_parameter("distance_pid_kp", 1.0)
        self.declare_parameter("distance_pid_ki", 0.02)
        self.declare_parameter("distance_pid_kd", 0.2)
        self.declare_parameter("linear_min_speed", 0.0)
        self.declare_parameter("linear_max_speed", 0.7)
        self.declare_parameter("linear_intergral_limit", 15.0)
        self.declare_parameter("yaw_pid_kp", 2.0)
        self.declare_parameter("yaw_pid_ki", 0.04)
        self.declare_parameter("yaw_pid_kd", 0.1)
        self.declare_parameter("angular_min_speed", 0.0)
        self.declare_parameter("angular_max_speed", 1.7)
        self.declare_parameter("angular_intergral_limit", 20.0)
        self.declare_parameter("control_loop_hz", 50.0)
        self.declare_parameter("x_tolerance", 0.02)
        self.declare_parameter("y_tolerance", 0.02)
        self.declare_parameter("yaw_tolerance", 0.03)
        self.declare_parameter("yaw_start_weight", 0.5)
        self.vx_init_ = self.get_parameter("vx_init").value
        self.vy_init_ = self.get_parameter("vy_init").value
        self.vyaw_init_ = self.get_parameter("vyaw_init").value
        self.max_obsulte_distance_ = array("f", [0.0, 0.0, 0.0])
        self.max_obsulte_distance_[0] = self.get_parameter("max_x").value
        self.max_obsulte_distance_[1] = self.get_parameter("max_y").value
        self.max_obsulte_distance_[2] = self.get_parameter("max_z").value
        self.dist_pid_ = PID()
        self.dist_pid_.kp = self.get_parameter("distance_pid_kp").value
        self.dist_pid_.ki = self.get_parameter("distance_pid_ki").value
        self.dist_pid_.kd = self.get_parameter("distance_pid_kd").value
        self.dist_pid_.output_min = self.get_parameter("linear_min_speed").value
        self.dist_pid_.output_max = self.get_parameter("linear_max_speed").value
        self.dist_pid_.i_min = -self.get_parameter("linear_intergral_limit").value
        self.dist_pid_.i_max = self.get_parameter("linear_intergral_limit").value
        self.yaw_pid_ = PID()
        self.yaw_pid_.kp = self.get_parameter("yaw_pid_kp").value
        self.yaw_pid_.ki = self.get_parameter("yaw_pid_ki").value
        self.yaw_pid_.kd = self.get_parameter("yaw_pid_kd").value
        self.yaw_pid_.output_min = self.get_parameter("angular_min_speed").value
        self.yaw_pid_.output_max = self.get_parameter("angular_max_speed").value
        self.yaw_pid_.i_min = -self.get_parameter("angular_intergral_limit").value
        self.yaw_pid_.i_max = self.get_parameter("angular_intergral_limit").value
        self.control_loop_hz_ = self.get_parameter("control_loop_hz").value
        self.x_tolerance_ = self.get_parameter("x_tolerance").value
        self.y_tolerance_ = self.get_parameter("y_tolerance").value
        self.yaw_tolerance_ = self.get_parameter("yaw_tolerance").value
        self.yaw_start_weight_ = self.get_parameter("yaw_start_weight").value
        self.goal_yaw_ = 0.0
        self.start_move_ = False
        self.start_pos_ = Point()
        self.current_pos_ = Point()
        self.start_yaw_ = 0.0
        self.current_yaw_ = 0.0
        self.current_quat_ = Quaternion()
        self.goal_position_ = array("f", [0.0, 0.0, 0.0])
        self.goal_yaw_ = 0.0
        self.last_time_ = self.get_clock().now()
        self.action_server_ = ActionServer(
            self,
            action_type=Nav,
            action_name="/nav",
            execute_callback=self.execute_cb,
            goal_callback=self.goal_cb,
            cancel_callback=self.cancle_cb,
        )
        self.odom_sub_ = self.create_subscription(Odometry, "odom", self.odom_cb, 10)
        self.twist_pub_ = self.create_publisher(Twist, "cmd_vel", 10)
        # self.timer = self.create_timer(1.0 / self.control_loop_hz_, self.on_timer)
        self.param_client_ = self.create_client(
            SetParameters, "/go2_twist_bridge/set_parameters"
        )
        while not self.param_client_.wait_for_service(timeout_sec=1.0):
            if not rclpy.ok():
                self.get_logger().error(
                    "Interrupted while waiting for the parameter server. Exiting."
                )
                return
            self.get_logger().info("Parameter Server connecting...")
        self.get_logger().info("Successfully connected to parameter server!")

    def execute_cb(self, server_goal_handle: ServerGoalHandle[Nav]) -> Nav.Result:
        feedback = Nav.Feedback()
        result = Nav.Result()
        goal: Nav.Goal = server_goal_handle.request
        rate = self.create_rate(self.control_loop_hz_)
        last_time = self.get_clock().now()
        while rclpy.ok():
            now = self.get_clock().now()
            dt = (now - last_time).nanoseconds * 1e-9
            last_time = now
            if dt <= 0.0:
                rate.sleep()
                continue
            remain_dist = Math_compute.compute_distance(
                goal.goal.position, self.current_pos_
            )
            x_err = goal.goal.position.x - self.current_pos_.x
            y_err = goal.goal.position.y - self.current_pos_.y
            yaw_err = Math_compute.normAngle(self.goal_yaw_ - self.current_yaw_)
            feedback.remaining_distance = remain_dist
            feedback.remaining_yaw_error = yaw_err
            server_goal_handle.publish_feedback(feedback)
            if server_goal_handle.is_cancel_requested:
                self.get_logger().warn("Goal canceled by client.")
                self.stop_move()
                result.final_pos.position = self.current_pos_
                result.final_pos.orientation = self.current_quat_
                server_goal_handle.canceled(result)
                return result
            x_reached = abs(x_err) < self.x_tolerance_
            y_reached = abs(y_err) < self.y_tolerance_
            yaw_reached = abs(yaw_err) < self.yaw_tolerance_
            if x_reached and y_reached and yaw_reached:
                self.get_logger().info(
                    " Goal reached, x_err=%.3f, y_err=%.3f, yaw_err=%.3f"
                    % (x_err, y_err, yaw_err)
                )
                self.stop_move()
                break
            vel_msg = Twist()
            vel_msg.angular.z = self.vyaw_init_
            ang_vel = self.yaw_pid_.compute(yaw_err, dt)
            if (not yaw_reached) and (abs(yaw_err) >= self.yaw_start_weight_):
                vel_msg.linear.x = 0.0
                vel_msg.linear.y = 0.0
                vel_msg.angular.z = ang_vel
                self.get_logger().info(
                    " yaw_err=%.3f, vel_yaw=%.3f " % (yaw_err, vel_msg.angular.z)
                )
                self.twist_pub_.publish(vel_msg)
                rate.sleep()
                continue
            vel_msg.linear.x = self.vx_init_
            vel_msg.linear.y = self.vy_init_
            if not x_reached:
                vel_msg.linear.x += self.dist_pid_.compute(x_err, dt)
                self.get_logger().info(
                    " x_err=%.3f, vel_x=%.3f" % (x_err, vel_msg.linear.x)
                )
            else:
                vel_msg.linear.x = 0.0
            if not y_reached:
                vel_msg.linear.y += self.dist_pid_.compute(y_err, dt)
                self.get_logger().info(
                    " y_err=%.3f, vel_y=%.3f" % (y_err, vel_msg.linear.y)
                )
            else:
                vel_msg.linear.y = 0.0
            if not yaw_reached:
                vel_msg.angular.z = ang_vel
                self.get_logger().info(
                    " yaw_err=%.3f, vel_yaw=%.3f " % (yaw_err, vel_msg.angular.z)
                )
            else:
                vel_msg.angular.z = 0.0
            self.twist_pub_.publish(vel_msg)
            rate.sleep()
        if rclpy.ok():
            result.final_pos.position = self.current_pos_
            result.final_pos.orientation = self.current_quat_
            server_goal_handle.succeed()
        return result

    def goal_cb(self, goal: Nav.Goal):
        goal_position = array(
            "f", [goal.goal.position.x, goal.goal.position.y, goal.goal.position.z]
        )
        for i in range(len(goal_position)):
            if abs(goal_position[i]) > self.max_obsulte_distance_[i]:
                self.get_logger().info(
                    "Goal position: %.2f is not in available scope: [x: %.2f, y: %.2f, z: %.2f]"
                    % (
                        goal_position[i],
                        self.max_obsulte_distance_[0],
                        self.max_obsulte_distance_[1],
                        self.max_obsulte_distance_[2],
                    )
                )
                return GoalResponse.REJECT
            else:
                self.goal_position_[i] = goal_position[i]
        self.start_pos_ = self.current_pos_
        self.start_yaw_ = self.current_yaw_
        _, _, self.goal_yaw_ = Math_compute.get_euler_from_quat(
            goal.goal.orientation.x,
            goal.goal.orientation.y,
            goal.goal.orientation.z,
            goal.goal.orientation.w,
        )
        self.get_logger().info(
            "Accepted goal position: [x: %.2f, y: %.2f, z: %.2f]"
            % (self.goal_position_[0], self.goal_position_[1], self.goal_position_[2])
        )
        self.get_logger().info("Accepted goal yaw: %.2f" % self.goal_yaw_)
        self.get_logger().info(
            "Current position: [x: %.2f, y: %.2f, z: %.2f]"
            % (self.current_pos_.x, self.current_pos_.y, self.current_pos_.z)
        )
        self.start_move()
        return GoalResponse.ACCEPT

    def cancle_cb(self):
        self.get_logger().warn("Received request to cancel goal.")
        self.stop_move()
        self.last_time_ = self.get_clock().now()
        return CancelResponse.ACCEPT

    def odom_cb(self, odom: Odometry):
        self.current_pos_ = odom.pose.pose.position
        self.current_quat_ = odom.pose.pose.orientation
        _, _, self.current_yaw_ = Math_compute.get_euler_from_quat(
            self.current_quat_.x,
            self.current_quat_.y,
            self.current_quat_.z,
            self.current_quat_.w,
        )
        if not self.start_move_:
            self.get_logger().info(
                "Current Position: [x: %.2f, y: %.2f, z: %.2f], Yaw: %.2f"
                % (
                    self.current_pos_.x,
                    self.current_pos_.y,
                    self.current_pos_.z,
                    self.curent_yaw_,
                )
            )
        return None

    # def on_timer(self):
    #     req = Request()
    #     req.header.identity.api_id = self.api_id
    #     js = {
    #         "x": self.get_parameter("x").value,
    #     }
    #     req.parameter = json.dumps(js)
    #     self.req_pub.publish(req)
    #     return None

    def stop_move(self):
        vel_msg = Twist()
        vel_msg.linear.x = 0.0
        vel_msg.linear.y = 0.0
        vel_msg.angular.z = 0.0
        movable = Parameter(
            name="movable",
            value=ParameterValue(type=ParameterType.PARAMETER_BOOL, bool=False),
        )
        req = SetParameters.Request()
        req.parameters = movable
        self.param_client_.call_async(req)
        self.twist_pub_.publish(vel_msg)
        self.dist_pid_.reset()
        self.yaw_pid_.reset()
        self.start_move_ = False
        return None

    def start_move(self):
        movable = Parameter(
            name="movable",
            value=ParameterValue(type=ParameterType.PARAMETER_BOOL, bool=True),
        )
        req = SetParameters.Request()
        req.parameters = movable
        self.param_client_.call_async(req)
        self.start_move_ = True
        return None


def main():
    rclpy.init()
    executor = MultiThreadedExecutor()
    executor.add_node(Go2NavServer())
    executor.spin()
    # rclpy.spin(Go2NavServer())
    rclpy.shutdown()


if __name__ == "__main__":
    main()

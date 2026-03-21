/*
    导航服务端
    需求：
        1. 处理客户端请求
            提交请求为geometry_msgs/msg/pose类型(目标位姿，单位米)
            如果目标点位于范围内则前进，否则认为数据无效，返回失败
        2. 处理客户端取消请求
            当客户端发送取消请求，停止机器人运动
        3. 产生连续反馈和最终结果
            根据机器人当前坐标，计算剩余距离，并周期性反馈给客户端
            当机器人到达目标位置后，响应机器人最终坐标
    实现：
        1. 创建action服务端
        2. 向go2_twist_bridge注入参数
        3. 订阅机器人里程计获取坐标
        4. PID控制器计算速度
        5. 向cml_vel发布速度消息控制机器人运动
*/

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "go2_tutorial_inter/action/nav.hpp"
#include "geometry_msgs/msg/pose.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "pid/pid.hpp"
#include "math_compute/euler_quaternion.hpp"
#include "math_compute/distance_angle_compute.hpp"

using namespace rclcpp_action;
using namespace std::placeholders;
using namespace std::chrono_literals;

class Go2NavServer : public rclcpp::Node
{
public:
    Go2NavServer() : Node("go2_nav_server")
    {
        RCLCPP_INFO(this->get_logger(), "Navigation Action Server Start!");
        // 参数声明
        this->declare_parameter<double>("vx_init", 0.0);
        this->declare_parameter<double>("vy_init", 0.0);
        this->declare_parameter<double>("vyaw_init", 0.0);
        this->declare_parameter<double>("max_x", 20.0);
        this->declare_parameter<double>("max_y", 20.0);
        this->declare_parameter<double>("max_z", 5.0);
        this->declare_parameter<double>("distance_pid_kp", 1.0);
        this->declare_parameter<double>("distance_pid_ki", 0.02);
        this->declare_parameter<double>("distance_pid_kd", 0.2);
        this->declare_parameter<double>("linear_min_speed", 0.0);
        this->declare_parameter<double>("linear_max_speed", 0.7);
        this->declare_parameter<double>("linear_intergral_limit", 15.0);
        this->declare_parameter<double>("yaw_pid_kp", 2.0);
        this->declare_parameter<double>("yaw_pid_ki", 0.04);
        this->declare_parameter<double>("yaw_pid_kd", 0.1);
        this->declare_parameter<double>("angular_min_speed", 0.0);
        this->declare_parameter<double>("angular_max_speed", 1.7);
        this->declare_parameter<double>("angular_intergral_limit", 20.0);
        this->declare_parameter<double>("control_loop_hz", 50.0);
        this->declare_parameter<double>("x_tolerance", 0.02);
        this->declare_parameter<double>("y_tolerance", 0.02);
        this->declare_parameter<double>("yaw_tolerance", 0.03);
        this->declare_parameter<double>("yaw_start_weight", 0.5);
        // 获取参数
        this->vx_init_ = this->get_parameter("vx_init").as_double();
        this->vy_init_ = this->get_parameter("vy_init").as_double();
        this->vyaw_init_ = this->get_parameter("vyaw_init").as_double();
        this->max_obsulte_distance_[0] = this->get_parameter("max_x").as_double();
        this->max_obsulte_distance_[1] = this->get_parameter("max_y").as_double();
        this->max_obsulte_distance_[2] = this->get_parameter("max_z").as_double();
        this->dist_pid_.kp = this->get_parameter("distance_pid_kp").as_double();
        this->dist_pid_.ki = this->get_parameter("distance_pid_ki").as_double();
        this->dist_pid_.kd = this->get_parameter("distance_pid_kd").as_double();
        this->dist_pid_.output_min = this->get_parameter("linear_min_speed").as_double();
        this->dist_pid_.output_max = this->get_parameter("linear_max_speed").as_double();
        this->dist_pid_.i_min = -this->get_parameter("linear_intergral_limit").as_double();
        this->dist_pid_.i_max = this->get_parameter("linear_intergral_limit").as_double();
        this->yaw_pid_.kp = this->get_parameter("yaw_pid_kp").as_double();
        this->yaw_pid_.ki = this->get_parameter("yaw_pid_ki").as_double();
        this->yaw_pid_.kd = this->get_parameter("yaw_pid_kd").as_double();
        this->yaw_pid_.output_min = this->get_parameter("angular_min_speed").as_double();
        this->yaw_pid_.output_max = this->get_parameter("angular_max_speed").as_double();
        this->yaw_pid_.i_min = -this->get_parameter("angular_intergral_limit").as_double();
        this->yaw_pid_.i_max = this->get_parameter("angular_intergral_limit").as_double();
        this->control_loop_hz_ = this->get_parameter("control_loop_hz").as_double();
        this->x_tolerance_ = this->get_parameter("x_tolerance").as_double();
        this->y_tolerance_ = this->get_parameter("y_tolerance").as_double();
        this->yaw_tolerance_ = this->get_parameter("yaw_tolerance").as_double();
        this->yaw_start_weight_ = this->get_parameter("yaw_start_weight").as_double();
        // 初始化参数
        this->goal_yaw_ = 0.0;
        this->start_move_ = false;
        // 创建action服务端
        this->action_server_ = rclcpp_action::create_server<go2_tutorial_inter::action::Nav>(
            this,
            "/nav",
            std::bind(&Go2NavServer::goal_cb, this, _1, _2),
            std::bind(&Go2NavServer::cancle_cb, this, _1),
            std::bind(&Go2NavServer::accept_cb, this, _1));
        // 里程计订阅器
        this->odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>("odom", 10, std::bind(&Go2NavServer::odom_cb, this, _1));
        // 创建速度发布器
        this->twist_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
        // 创建参数客户端
        this->param_client_ = std::make_shared<rclcpp::AsyncParametersClient>(this, "go2_twist_bridge");
        // 参数客户端连接到参数服务端节点
        while (!this->param_client_->wait_for_service(1s))
        {
            // 防止进入死循环，按Ctrl+C退出
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the parameter server. Exiting.");
                return;
            }
            RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Parameter Server connecting...");
        }
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Successfully connected to parameter server!");
    }

private:
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    rclcpp::AsyncParametersClient::SharedPtr param_client_;
    rclcpp_action::Server<go2_tutorial_inter::action::Nav>::SharedPtr action_server_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr twist_pub_;
    rclcpp::Time last_time_;
    geometry_msgs::msg::Point start_pos_;
    geometry_msgs::msg::Point current_pos_;
    geometry_msgs::msg::Quaternion current_quat_;
    pid::PID dist_pid_;
    pid::PID yaw_pid_;
    bool start_move_;
    double start_yaw_;
    double curent_yaw_;
    double max_obsulte_distance_[3];
    double goal_position_[3];
    double goal_yaw_;
    double yaw_start_weight_;
    double control_loop_hz_;
    double x_tolerance_;
    double y_tolerance_;
    double yaw_tolerance_;
    double vx_init_;
    double vy_init_;
    double vyaw_init_;

    // 处理客户端请求
    GoalResponse goal_cb(const GoalUUID &uuid, std::shared_ptr<const go2_tutorial_inter::action::Nav::Goal> goal)
    {
        // 告诉编译器uuid未使用，避免警告
        (void)uuid;
        // 获取请求数据
        double goal_position[3];
        goal_position[0] = goal->goal.position.x;
        goal_position[1] = goal->goal.position.y;
        goal_position[2] = goal->goal.position.z;
        for (int i = 0; i < 2; i++)
        {
            if (std::abs(goal_position[i]) > this->max_obsulte_distance_[i])
            {
                RCLCPP_INFO(this->get_logger(),
                            "Goal position: %.2f is not in available scope: [x: %.2f, y: %.2f, z: %.2f]",
                            goal_position[i],
                            -this->max_obsulte_distance_[0],
                            this->max_obsulte_distance_[1],
                            this->max_obsulte_distance_[2]);
                return GoalResponse::REJECT;
            }
            else
            {
                this->goal_position_[i] = goal_position[i];
            }
        }
        // 合法则控制Go2运动至目标位姿
        this->start_pos_ = this->current_pos_;
        this->start_yaw_ = this->curent_yaw_;
        auto [roll, pitch, yaw] = math_compute::EulerQuaternion::getEulerFromQuat(
            goal->goal.orientation.x,
            goal->goal.orientation.y,
            goal->goal.orientation.z,
            goal->goal.orientation.w);
        this->goal_yaw_ = yaw;
        RCLCPP_INFO(this->get_logger(), "Accepted goal position: [x: %.2f, y: %.2f, z: %.2f]",
                    this->goal_position_[0], this->goal_position_[1], this->goal_position_[2]);
        RCLCPP_INFO(this->get_logger(), "Accepted goal yaw: %.2f", this->goal_yaw_);
        RCLCPP_INFO(this->get_logger(), "Current position: [x: %.2f, y: %.2f, z: %.2f]",
                    this->current_pos_.x, this->current_pos_.y, this->current_pos_.z);
        // 注入参数，控制机器人运动
        this->start_move();
        // 返回接受请求
        return GoalResponse::ACCEPT_AND_EXECUTE;
    }
    // 处理客户端取消请求
    CancelResponse cancle_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handle)
    {
        // 告诉编译器server_goal_handler未使用，避免警告
        (void)server_goal_handle;
        RCLCPP_WARN(this->get_logger(), "Received request to cancel goal.");
        // 停止Go2运动
        this->stop_move();
        this->last_time_ = this->now();
        // 返回接受取消请求
        return CancelResponse::ACCEPT;
    }
    // 处理客户端请求被接受后的操作(主逻辑实现)
    void accept_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handle)
    {
        // 创建子线程处理请求
        std::thread(std::bind(&Go2NavServer::executable_cb, this, _1), server_goal_handle).detach();
        return;
    }
    void odom_cb(const nav_msgs::msg::Odometry::SharedPtr odom)
    {
        // 获取机器人当前在odom坐标系下位置
        this->current_pos_ = odom->pose.pose.position;
        // 获取机器人当前在odom坐标系下的姿态四元数
        this->current_quat_ = odom->pose.pose.orientation;
        // 获取机器人当前在odom坐标系下的姿态偏航角
        auto [roll, pitch, yaw] = math_compute::EulerQuaternion::getEulerFromQuat(
            this->current_quat_.x,
            this->current_quat_.y,
            this->current_quat_.z,
            this->current_quat_.w);
        this->curent_yaw_ = yaw;
        if (!this->start_move_)
        {
            RCLCPP_INFO(this->get_logger(), "Current Position: [x: %.2f, y: %.2f, z: %.2f], Yaw: %.2f",
                        this->current_pos_.x, this->current_pos_.y, this->current_pos_.z, this->curent_yaw_);
        }
        return;
    }
    void stop_move()
    {
        // 设置速度为0
        geometry_msgs::msg::Twist vel_msg;
        vel_msg.linear.x = 0.0;
        vel_msg.linear.y = 0.0;
        vel_msg.angular.z = 0.0;
        // 注入参数，停止Go2运动
        this->param_client_->set_parameters({rclcpp::Parameter("movable", false)});
        // 发布速度为0的消息，确保机器人停止
        this->twist_pub_->publish(vel_msg);
        // 重置PID控制器
        this->dist_pid_.reset();
        this->yaw_pid_.reset();
        // 停止运动标志
        this->start_move_ = false;
        return;
    }
    void start_move()
    {
        // 注入参数，允许Go2运动
        this->param_client_->set_parameters({rclcpp::Parameter("movable", true)});
        // 开始运动标志
        this->start_move_ = true;
        return;
    }
    // 请求处理子线程回调函数
    // TODO: 目前仅实现了位置控制，未实现偏航角控制
    void executable_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handle)
    {
        auto feedback = std::make_shared<go2_tutorial_inter::action::Nav::Feedback>(); // 反馈消息
        auto result = std::make_shared<go2_tutorial_inter::action::Nav::Result>();     // 最终结果消息
        // 1 生成连续反馈
        rclcpp::Rate rate(this->control_loop_hz_); // 反馈频率
        rclcpp::Time last_time = this->now();
        // 控制循环
        while (rclcpp::ok())
        {
            auto now = this->now();
            double dt = (now - last_time).seconds();
            last_time_ = now;
            if (dt <= 0.0)
            {
                // 时间倒退或者dt太小，则跳过该次循环
                rate.sleep();
                continue;
            }
            // 计算剩余距离
            double remain_dist = math_compute::DistanceAngleCompute::compute_distance(server_goal_handle->get_goal()->goal.position, this->current_pos_);
            double x_err = server_goal_handle->get_goal()->goal.position.x - this->current_pos_.x;
            double y_err = server_goal_handle->get_goal()->goal.position.y - this->current_pos_.y;
            double yaw_err = math_compute::DistanceAngleCompute::normAngle(this->goal_yaw_ - this->curent_yaw_);
            // 发布剩余距离反馈
            feedback->remaining_distance = remain_dist;
            feedback->remaining_yaw_error = yaw_err;
            server_goal_handle->publish_feedback(feedback);
            // 循环退出条件判断:
            // 1.1 客户端取消请求
            if (server_goal_handle->is_canceling())
            {
                RCLCPP_WARN(this->get_logger(), "Goal canceled by client.");
                // 停止机器人运动
                this->stop_move();
                // 响应取消结果
                result->final_pos.position = this->current_pos_;
                result->final_pos.orientation = this->current_quat_;
                server_goal_handle->canceled(result);
                return;
            }
            // 1.2 到达目标位置(剩余距离小于阈值)
            bool x_reached = (std::abs(x_err) <= this->x_tolerance_);
            bool y_reached = (std::abs(y_err) <= this->y_tolerance_);
            bool yaw_reached = (std::abs(yaw_err) <= this->yaw_tolerance_);
            if (x_reached && y_reached && yaw_reached)
            {
                RCLCPP_INFO(this->get_logger(), " Goal reached, x_err=%.3f, y_err=%.3f, yaw_err=%.3f", x_err, y_err, yaw_err);
                this->stop_move();
                break;
            }
            // 1.3 PID控制速度并发布
            geometry_msgs::msg::Twist vel_msg;
            vel_msg.angular.z = this->vyaw_init_;
            double ang_vel = yaw_pid_.compute(yaw_err, dt);
            // 判断如果偏航角误差较大，则优先进行角度调整
            if (!yaw_reached && (std::abs(yaw_err) >= this->yaw_start_weight_))
            {
                vel_msg.linear.x = 0.0;
                vel_msg.linear.y = 0.0;
                vel_msg.angular.z = ang_vel;
                RCLCPP_INFO(this->get_logger(), " yaw_err=%.3f, vel_yaw=%.3f ", yaw_err, vel_msg.angular.z);
                this->twist_pub_->publish(vel_msg);
                rate.sleep();
                continue;
            }
            vel_msg.linear.x = this->vx_init_;
            vel_msg.linear.y = this->vy_init_;
            if (!x_reached)
            {
                vel_msg.linear.x = dist_pid_.compute(x_err, dt);
                RCLCPP_INFO(this->get_logger(), " x_err=%.3f, vel_x=%.3f", x_err, vel_msg.linear.x);
            }
            else
            {
                vel_msg.linear.x = 0.0;
            }
            if (!y_reached)
            {
                vel_msg.linear.y = dist_pid_.compute(y_err, dt);
                RCLCPP_INFO(this->get_logger(), " y_err=%.3f, vel_y=%.3f", y_err, vel_msg.linear.y);
            }
            else
            {
                vel_msg.linear.y = 0.0;
            }
            if (!yaw_reached)
            {
                vel_msg.angular.z = ang_vel;
                RCLCPP_INFO(this->get_logger(), " yaw_err=%.3f, vel_yaw=%.3f", yaw_err, vel_msg.angular.z);
            }
            else
            {
                vel_msg.angular.z = 0.0;
            }
            this->twist_pub_->publish(vel_msg);
            rate.sleep();
        }
        // 2. 生成最终结果
        if (rclcpp::ok())
        {
            // 设置最终结果
            result->final_pos.position = this->current_pos_;
            result->final_pos.orientation = this->current_quat_;
            // 响应成功结果
            server_goal_handle->succeed(result);
        }
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2NavServer>());
    rclcpp::shutdown();
    return 0;
}
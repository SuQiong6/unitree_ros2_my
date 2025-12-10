/*
    导航服务端
    需求：
        1. 处理客户端请求
            提交请求为float类型(前进距离，单位米)
            如果大于0则前进，否则认为数据无效，返回失败
        2. 处理客户端取消请求
            当客户端发送取消请求，停止机器人运动
        3. 产生连续反馈和最终结果
            根据机器人当前坐标，结合起点坐标和前进距离，计算剩余距离，并周期性反馈给客户端
            当机器人到达目标位置后，响应机器人最终坐标
    实现：
        1. 创建action服务端
        2. 向Go2_ctrl注入参数
        3. 订阅机器人里程计获取坐标
*/

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "go2_tutorial_inter/action/nav.hpp"
// #include "geometry_msgs/msg/point.hpp"
#include "geometry_msgs/msg/pose.hpp"
#include "sport_model.hpp"
#include "tf2/LinearMath/Quaternion.hpp"
#include "tf2/LinearMath/Matrix3x3.hpp"
#include "geometry_msgs/msg/twist.hpp"
// #include "unitree_api/msg/request.hpp"
// #include "nlohmann/json.hpp"

using namespace rclcpp_action;
using namespace std::placeholders;
using namespace std::chrono_literals;

struct PID
{
    double kp;
    double ki;
    double kd;

    double integral = 0.0;
    double prev_error = 0.0;
    bool has_prev = false;

    double i_min = -1e3;
    double i_max = 1e3;

    double output_min = -1e3;
    double output_max = 1e3;

    double compute(double error, double dt)
    {
        if (dt <= 0.0)
        {
            dt = 1e-3; // 防止除零
        }

        // 积分
        integral += error * dt;
        if (integral > i_max)
            integral = i_max;
        if (integral < i_min)
            integral = i_min;

        // 微分
        double derivative = 0.0;
        if (has_prev)
        {
            derivative = (error - prev_error) / dt;
        }
        else
        {
            derivative = 0.0;
            has_prev = true;
        }

        prev_error = error;

        double u = kp * error + ki * integral + kd * derivative;

        if (u > output_max)
            u = output_max;
        if (u < output_min)
            u = output_min;

        return u;
    }

    void reset()
    {
        integral = 0.0;
        prev_error = 0.0;
        has_prev = false;
    }
};

class Go2NavServer : public rclcpp::Node
{
public:
    Go2NavServer() : Node("go2_nav_server")
    {
        RCLCPP_INFO(this->get_logger(), "Navigation Action Server Start!");
        // 参数声明
        this->declare_parameter("vx", 0.0);
        this->declare_parameter("vy", 0.0);
        this->declare_parameter("vyaw", 0.0);
        this->declare_parameter("max_x", 20.0);
        this->declare_parameter("max_y", 20.0);
        this->declare_parameter("max_z", 5.0);
        // 获取参数
        this->max_obsulte_distance_[0] = this->get_parameter("max_x").as_double();
        this->max_obsulte_distance_[1] = this->get_parameter("max_y").as_double();
        this->max_obsulte_distance_[2] = this->get_parameter("max_z").as_double();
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
                RCLCPP_ERROR(this->get_logger(), "Interrupted while waiting for the service. Exiting.");
                return;
            }
            RCLCPP_INFO(this->get_logger(), "Parameter Server connecting...");
        }
        RCLCPP_INFO(this->get_logger(), "Successfully connected to parameter server!");
    }

private:
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    rclcpp::AsyncParametersClient::SharedPtr param_client_;
    rclcpp_action::Server<go2_tutorial_inter::action::Nav>::SharedPtr action_server_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr twist_pub_;
    geometry_msgs::msg::Point start_pos_;
    geometry_msgs::msg::Point current_pos_;
    double start_yaw_;
    double curent_yaw_;
    double max_obsulte_distance_[3];
    double goal_position_[3];
    double goal_yaw_;
    PID point_pid_;
    PID yaw_pid_;

    // 处理客户端请求
    GoalResponse goal_cb(const GoalUUID &uuid, std::shared_ptr<const go2_tutorial_inter::action::Nav::Goal> goal)
    {
        // 获取请求数据
        double goal_position[3];
        goal_position[0] = goal->goal.position.x;
        goal_position[1] = goal->goal.position.y;
        goal_position[2] = goal->goal.position.z;
        // TODO: 先只做了xy平面内的简单导航，后续可扩展z轴控制
        for (int i = 0; i < 2; i++)
        {
            if (std::abs(goal_position[i]) > this->max_obsulte_distance_[i])
            {
                RCLCPP_INFO(this->get_logger(), "Goal position[%d]: %.2f is not in available scope: [x: %.2f, y: %.2f, z: %.2f]",
                            i, goal_position[i], -this->max_obsulte_distance_[0], this->max_obsulte_distance_[1], this->max_obsulte_distance_[2]);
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
        this->goal_yaw_ = this->getYawFromQuat(
            goal->goal.orientation.x,
            goal->goal.orientation.y,
            goal->goal.orientation.z,
            goal->goal.orientation.w);

        RCLCPP_INFO(this->get_logger(), "Accepted goal position: [x: %.2f, y: %.2f, z: %.2f]",
                    this->goal_position_[0], this->goal_position_[1], this->goal_position_[2]);
        RCLCPP_INFO(this->get_logger(), "Accepted goal yaw: %.2f", this->goal_yaw_);
        // 注入参数，控制机器人运动
        // this->start_move();
        // 返回接受请求
        return GoalResponse::ACCEPT_AND_EXECUTE;
    }
    // 处理客户端取消请求
    CancelResponse cancle_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler)
    {
        RCLCPP_WARN(this->get_logger(), "Received request to cancel goal.");
        // 停止Go2运动
        this->stop_move();
        // 返回接受取消请求
        return CancelResponse::ACCEPT;
    }
    // 处理客户端请求被接受后的操作(主逻辑实现)
    void accept_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler)
    {
        // 创建子线程处理请求
        std::thread(std::bind(&Go2NavServer::executable_cb, this, _1), server_goal_handler).detach();
    }
    void odom_cb(const nav_msgs::msg::Odometry::SharedPtr odom)
    {
        // 获取机器人当前位置
        this->current_pos_ = odom->pose.pose.position;
        this->curent_yaw_ = this->getYawFromQuat(
            odom->pose.pose.orientation.x,
            odom->pose.pose.orientation.y,
            odom->pose.pose.orientation.z,
            odom->pose.pose.orientation.w);
    }
    void stop_move()
    {
        // 设置速度为0
        geometry_msgs::msg::Twist vel_msg;
        vel_msg.linear.x = 0.0;
        vel_msg.linear.y = 0.0;
        vel_msg.angular.z = 0.0;
        // 注入参数，停止Go2运动
        this->param_client_->set_parameters({
            rclcpp::Parameter("movable", false),
        });
        // 发布速度为0的消息，确保机器人停止
        this->twist_pub_->publish(vel_msg);
        return;
    }
    void start_move()
    {
        return;
    }
    // 请求处理子线程回调函数
    void executable_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler)
    {
        // float goal = server_goal_handler->get_goal()->goal;
        // 1. 生成连续反馈
        rclcpp::Rate rate(10.0); // 1Hz反馈频率
        while (!rclcpp::ok())
        {
            // 生成剩余距离
            // float remain_distance = std::sqrt(std::pow(goal -));

            // 发布剩余距离反馈

            // 循环退出条件判断: 1. 到达目标位置 2. 客户端取消请求

            rate.sleep();
        }

        // 2. 生成最终结果
    }
    // 从四元数计算偏航角
    double getYawFromQuat(double x, double y, double z, double w)
    {
        tf2::Quaternion q(x, y, z, w);
        double roll, pitch, yaw;
        tf2::Matrix3x3(q).getRPY(roll, pitch, yaw);
        return yaw;
    }
    // 归一化角度到[-pi, pi]
    double normAngle(double a)
    {
        while (a > M_PI)
            a -= 2.0 * M_PI;
        while (a < -M_PI)
            a += 2.0 * M_PI;
        return a;
    }
    // 计算两点间距离
    float compute_distance(const geometry_msgs::msg::Point start_position, const geometry_msgs::msg::Point goal_position)
    {
        float dx = goal_position.x - start_position.x;
        float dy = goal_position.y - start_position.y;
        float dz = goal_position.z - start_position.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2NavServer>());
    rclcpp::shutdown();
    return 0;
}
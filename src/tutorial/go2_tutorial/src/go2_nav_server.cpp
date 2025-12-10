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
#include "geometry_msgs/msg/point.hpp"
#include "sport_model.hpp"

using namespace rclcpp_action;
using namespace std::placeholders;
using namespace std::chrono_literals;

class Go2NavServer : public rclcpp::Node
{
public:
    Go2NavServer() : Node("go2_nav_server")
    {
        RCLCPP_INFO(this->get_logger(), "Navigation Action Server Start!");
        // 创建action服务端
        this->action_server_ = rclcpp_action::create_server<go2_tutorial_inter::action::Nav>(
            this,
            "/nav",
            std::bind(&Go2NavServer::goal_cb, this, _1, _2),
            std::bind(&Go2NavServer::cancle_ab, this, _1),
            std::bind(&Go2NavServer::accept_cb, this, _1));
        // 里程计订阅器
        this->odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>("odom", 10, std::bind(&Go2NavServer::odom_cb, this, _1));
        // 创建参数客户端
        this->param_client_ = std::make_shared<rclcpp::AsyncParametersClient>(this, "go2_ctrl");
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
    geometry_msgs::msg::Point current_pos_;
    GoalResponse goal_cb(const GoalUUID &uuid, std::shared_ptr<const go2_tutorial_inter::action::Nav::Goal> goal)
    {
    }
    CancelResponse cancle_ab(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler)
    {
    }
    void accept_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler)
    {
    }
    void odom_cb(const nav_msgs::msg::Odometry::SharedPtr odom)
    {
        // 获取机器人当前位置
        this->current_pos_ = odom->pose.pose.position;
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2NavServer>());
    rclcpp::shutdown();
    return 0;
}
/*
    需求：订阅里程计消息，当机器人位移超出指定阈值，输出机器人此刻的坐标
    实现流程：
        1. 订阅里程计消息
        2. 在订阅器的回调函数中，计算当前机器人位置与上一个记录点的距离，如果距离大于阈值就输出坐标，并更新记录点
*/

#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"

using namespace std::placeholders;

class Go2State : public rclcpp::Node
{
public:
    Go2State() : Node("go2_state")
    {
        RCLCPP_INFO(this->get_logger(), "Go2 State node started!");
        this->last_x_ = 0.0;
        this->last_y_ = 0.0;
        this->last_msg_ = true;
        this->declare_parameter("threshold", 0.5);
        this->threshold_ = this->get_parameter("threshold").as_double();
        odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "odom", 10, std::bind(&Go2State::odom_cb, this, _1));
    }

private:
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    double last_x_, last_y_;
    bool last_msg_;
    double threshold_;

    void odom_cb(const nav_msgs::msg::Odometry::SharedPtr odom)
    {
        // 初始化第一个记录点的数据
        // 获取当前坐标
        double x = odom->pose.pose.position.x;
        double y = odom->pose.pose.position.y;
        // 如果是第一次订阅到该消息，则赋值
        if (last_msg_)
        {
            this->last_x_ = x;
            this->last_y_ = y;
            this->last_msg_ = false;
            return;
        }
        // 计算是否超出阈值
        double x_diff = x - this->last_x_;
        double y_diff = y - this->last_y_;
        if (double distance = sqrt(x_diff * x_diff + y_diff * y_diff); distance >= this->threshold_)
        {
            RCLCPP_INFO(this->get_logger(), "Location: (%.2f, %.2f)", x, y);
            this->last_x_ = x;
            this->last_y_ = y;
            this->last_msg_ = true;
        }
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2State>());
    rclcpp::shutdown();
}

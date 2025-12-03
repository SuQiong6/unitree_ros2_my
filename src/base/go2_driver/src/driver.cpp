/*
    需求：该节点启动时，需要实现三个主要功能：
        1. 发布里程计消息；
        2. 广播里程计相关坐标变换；
        3. 发布关节状态消息。
    分析1：发布里程计消息
        1. 了解里程计消息字段；
        2. 数据获取的相关话题(Go2已发布相关话题)；
        3. 在功能实现上，先订阅状态话题，并转换为里程计消息，然后再发布。
    分析2：广播里程计相关坐标变换
        1. 需要发布机器人基坐标系与odom坐标系的相对关系；
        2. 坐标系相对关系可以从里程计话题中获取(Go2已发布相关话题)；
        3. 在功能实现上，先订阅相关话题，并发布。
    分析3：发布关节状态消息
        1. 了解关节状态消息；
        2. 数据获取的相关话题(Go2已发布相关话题)；
        3. 在功能实现上，先订阅低层状态话题，并转换为关节状态消息，然后再发布。
*/

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "unitree_go/msg/low_state.hpp"
#include "unitree_go/msg/imu_state.hpp"
#include "unitree_go/msg/motor_state.hpp"
#include "unitree_go/msg/sport_mode_state.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "tf2/LinearMath/Quaternion.h"
#include "geometry_msgs/msg/transform_stamped.hpp"

using namespace std::placeholders;

class Driver : public rclcpp::Node
{
public:
    Driver() : Node("driver")
    {
        RCLCPP_INFO(this->get_logger(), "Driver node started!");
        // 声明参数
        this->declare_parameter("publish_odom_tf", true);
        this->declare_parameter("odom_frame", "odom");
        this->declare_parameter("base_frame", "base");
        // 获取参数
        odom_frame_ = this->get_parameter("odom_frame").as_string();
        base_frame_ = this->get_parameter("base_frame").as_string();
        publish_tf_ = this->get_parameter("publish_odom_tf").as_bool();
        // 坐标变换广播器
        tf_bro_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
        // 高层状态订阅器
        mode_sub_ = this->create_subscription<unitree_go::msg::SportModeState>(
            "/lf/sportmodestate", 10, std::bind(&Driver::mode_cb, this, _1));
        // 里程计发布器
        odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("odom", 10);
    }

private:
    // 广播坐标变换
    std::unique_ptr<tf2_ros::TransformBroadcaster> tf_bro_;
    // 是否发布坐标变换
    bool publish_tf_;
    // Go2的状态订阅器
    rclcpp::Subscription<unitree_go::msg::SportModeState>::SharedPtr mode_sub_;
    // 里程计发布器
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
    // 坐标系参数
    std::string odom_frame_, base_frame_;
    // 高层状态订阅器回调函数
    void mode_cb(const unitree_go::msg::SportModeState::SharedPtr mode)
    {
        // 读取高层状态数据unitree_go/msg/SportModeState数据转换为nav_msgs/msg/Odometry里程计数据并发布
        nav_msgs::msg::Odometry odom;
        // 组织里程计数据
        // 消息头
        odom.header.stamp.sec = mode->stamp.sec;
        odom.header.stamp.nanosec = mode->stamp.nanosec;
        odom.header.frame_id = odom_frame_; // 里程计坐标系
        odom.child_frame_id = base_frame_; // 机器人基坐标系
        // 位姿
        odom.pose.pose.position.x = mode->position[0];
        odom.pose.pose.position.y = mode->position[1];
        odom.pose.pose.position.z = mode->position[2];
        odom.pose.pose.orientation.w = mode->imu_state.quaternion[0];
        odom.pose.pose.orientation.x = mode->imu_state.quaternion[1];
        odom.pose.pose.orientation.y = mode->imu_state.quaternion[2];
        odom.pose.pose.orientation.z = mode->imu_state.quaternion[3];
        // 速度
        odom.twist.twist.linear.x = mode->velocity[0];
        odom.twist.twist.linear.y = mode->velocity[1];
        odom.twist.twist.linear.z = mode->velocity[2];
        odom.twist.twist.angular.z = mode->yaw_speed;
        // 发布nav_msgs/msg/Odometry里程计消息
        odom_pub_->publish(odom);

        // 判断是否发布坐标变换
        if (!publish_tf_)
        {
            return;
        }
        // 发布坐标变换
        // 组织坐标变换数据geometry_msgs/msg/TransformStamped
        geometry_msgs::msg::TransformStamped transform;
        transform.header.stamp = this->now();
        transform.header.frame_id = odom_frame_;
        transform.child_frame_id = base_frame_;
        // 设置两坐标系之间的偏移量
        transform.transform.translation.x = odom.pose.pose.position.x;
        transform.transform.translation.y = odom.pose.pose.position.y;
        transform.transform.translation.z = odom.pose.pose.position.z;
        // 设置两坐标系之间的旋转变换
        transform.transform.rotation = odom.pose.pose.orientation;
        // 广播坐标系变换
        tf_bro_->sendTransform(transform);
    }
};

int main(const int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Driver>());
    rclcpp::shutdown();

    return 0;
}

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
#include <sensor_msgs/msg/joint_state.hpp>
#include "unitree_go//msg/low_state.hpp"
#include "unitree_go/msg/imu_state.hpp"
#include "unitree_go/msg/motor_state.hpp"
#include "unitree_go/msg/sport_mode_state.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "tf2/LinearMath/Quaternion.h"

using namespace std::placeholders;

class Driver : public rclcpp::Node
{
public:
    Driver() : Node("driver")
    {
        this->declare_parameter("publish_odom_tf", true);
        this->declare_parameter("odom_frame", "odom");
        this->declare_parameter("base_frame", "base");
    }
};

int main(const int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Driver>());
    rclcpp::shutdown();

    return 0;
}

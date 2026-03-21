/*
    需求：订阅Twist消息，并转换为Go2所需的Request消息以控制Go2运动
    实现：
        1. 创建一个Request消息的发布对象；
        2. 创建一个Twist消息的订阅对象；
        3. 在回调函数中实现消息的转换以及发布。
*/

#include "rclcpp/rclcpp.hpp"
#include "unitree_api/msg/request.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sport_model.hpp"
#include "nlohmann/json.hpp"

using namespace std::placeholders;

class TwistBridge : public rclcpp::Node
{
public:
    TwistBridge() : Node("go2_twist_bridge")
    {
        RCLCPP_INFO(this->get_logger(), "convert geometry_msgs/msg/Twist to unitre_api/msg/Request, and publish it.");
        // 声明参数
        this->declare_parameter<bool>("movable", true);
        // 创建Go2速度指令发布对象(unitree_api/msg/Request类型，发布至话题/api/sport/request)
        request_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
        // 创建ROS2速度指令订阅对象(geometry_msgs/msg/Twist类型，订阅话题/cmd_vel)
        twist_sub_ = this->create_subscription<geometry_msgs::msg::Twist>("cmd_vel", 10,
                                                                          std::bind(&TwistBridge::twist_cb,
                                                                                    this, _1));
    }

private:
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr request_pub_;
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr twist_sub_;

    void twist_cb(const geometry_msgs::msg::Twist::SharedPtr twist)
    {
        // 检查机器人是否允许移动
        if (!this->get_parameter("movable").as_bool())
        {
            RCLCPP_WARN(this->get_logger(), "Robot is not allowed to move! Set parameter 'movable' to true to enable movement.");
            unitree_api::msg::Request request;
            request.header.identity.api_id = ROBOT_SPORT_API_ID_STOPMOVE;
            request_pub_->publish(request);
            return;
        }
        // 在回调函数中实现消息类型的转换并发布
        unitree_api::msg::Request request;
        // 获取速度
        double x = twist->linear.x;
        double y = twist->linear.y;
        double z = twist->angular.z;
        // 默认api_id为平衡站立
        auto api_id = ROBOT_SPORT_API_ID_BALANCESTAND;
        if (x != 0 || y != 0 || z != 0)
        {
            // 设置api_id为移动
            api_id = ROBOT_SPORT_API_ID_MOVE;
            // 设置参数 --- 组织一个字符串样式的速度指令
            nlohmann::json js;
            js["x"] = x;
            js["y"] = y;
            js["z"] = z;
            request.parameter = js.dump();
        }
        request.header.identity.api_id = api_id;
        // 发布消息
        request_pub_->publish(request);
    }
};

int main(const int argc, char **argv)
{
    // 1. 初始化ROS2客户端
    rclcpp::init(argc, argv);
    // 2. 调用spin函数，并传入节点对象指针
    rclcpp::spin(std::make_shared<TwistBridge>());
    // 3. 资源释放
    rclcpp::shutdown();
    return 0;
}

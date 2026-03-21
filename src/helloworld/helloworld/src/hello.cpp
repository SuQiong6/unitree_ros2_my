/*
    需求：编写一个程序，控制Go2打招呼。
    流程：
        1. 创建发布对象；
        2. 创建定时器；
        3. 定时器中，调用发布对象发布速度指令。
*/

// 包含头文件
#include "rclcpp/rclcpp.hpp" // ROS2 C++客户端库
#include "unitree_api/msg/request.hpp" // unitree_api消息类型

using namespace std::chrono_literals; // 使用时间字面量，如1s表示1秒

class HelloWorld : public rclcpp::Node
{
public:
    HelloWorld() : Node("helloworld")
    {
        // 输出日志，表示节点创建成功
        RCLCPP_INFO(this->get_logger(), "HelloWorld创建!");
        // 创建发布对象，发布消息模板为unitree_api/msg/Request，话题名为/api/sport/request，qos设置队列长度为10
        // 由于DDS发布消息很快，订阅处理可能较慢，因此设置只保存最近10条消息
        pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
        // 创建定时器，周期1s，回调函数为on_timer
        timer_ = this->create_wall_timer(1s, std::bind(&HelloWorld::on_timer, this));
    }

private:
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr pub_; // 创建发布对象，发布消息模板为unitree_api/msg/Request
    rclcpp::TimerBase::SharedPtr timer_;

    // 在定时器回调函数中发布消息，内容为api_id=1016（打招呼）
    void on_timer()
    {
        // 创建发布对象，从而发布速度指令
        unitree_api::msg::Request request;
        // 配置发布对象字段，可以根据unitree_api/msg/Request数据类型模板定义
        request.header.identity.api_id = 1016;
        pub_->publish(request);
    }
};

int main(int argc, char* argv[])
{
    // 启动ROS2，读取命令行参数
    rclcpp::init(argc, argv);
    // 创建一个新的ROS2节点对象，类型为HelloWorld
    rclcpp::spin(std::make_shared<HelloWorld>());
    rclcpp::shutdown();
    return 0;
}

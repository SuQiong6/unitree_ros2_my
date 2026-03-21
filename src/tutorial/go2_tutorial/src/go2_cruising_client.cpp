/*
    需求：客户端向服务端发送整型数据，并接受服务端的响应结果
    流程：
        1. 判断数据是否合法；
        2. ROS2初始化；
        3. 创建自定义节点类对象；
        4. 连接服务端;
        5. 连接成功后向服务端发送数据；
        6. 处理响应结果；
        7. 资源释放。
*/

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "go2_tutorial_inter/srv/cruising.hpp"

using namespace std::chrono_literals;

class Go2CruisingClient : public rclcpp::Node
{
public:
    Go2CruisingClient() : Node("go2_cruising_client")
    {
        RCLCPP_INFO(this->get_logger(), "Go2 Cruising Client node started!");
        this->cru_client_ = this->create_client<go2_tutorial_inter::srv::Cruising>("cruising");
    }

    // 连接服务端
    bool connet_server()
    {
        while (!this->cru_client_->wait_for_service(1s))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Connecting to server filed!");
                return false;
            }
            RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Connecting to server...");
        }
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Successfully connected to server!");
        return true;
    }

    // 发送请求并响应结果
    auto send_request(const int32_t flag)
    {
        // 创建请求对象
        auto request = std::make_shared<go2_tutorial_inter::srv::Cruising::Request>();
        // 组织请求数据
        request->flag = flag;
        // 异步发送请求
        return this->cru_client_->async_send_request(request);
    }

private:
    rclcpp::Client<go2_tutorial_inter::srv::Cruising>::SharedPtr cru_client_;
};

bool isInteger(const std::string &s)
{
    try
    {
        size_t idx;
        std::stoi(s, &idx);     // idx 记录成功转换的最后位置
        return idx == s.size(); // 要求整个字符串都是数字
    }
    catch (...)
    {
        return false;
    }
}

int main(const int argc, const char **argv)
{
    // 判读数据是否合法
    if (argc != 2)
    {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Please provide one integer type flag data!");
        return 1;
    }
    if (!isInteger(argv[1]))
    {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Please provide one integer type flag data!");
        return 1;
    }
    // 初始化ROS2客户端节点
    rclcpp::init(argc, argv);
    // 创建节点
    auto client = std::make_shared<Go2CruisingClient>();
    // 连接服务端
    if (auto flag = client->connet_server(); !flag)
    {
        return 1;
    }
    // 连接成功后向服务端发送数据
    auto response_future = client->send_request(atoi(argv[1]));
    // 处理响应结果
    if (rclcpp::spin_until_future_complete(client, response_future) == rclcpp::FutureReturnCode::SUCCESS)
    {
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Response success!");
        // 获取响应指针
        auto response = response_future.get();
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Robot Location: (%.2f, %.2f)", response->point.x, response->point.y);
    }
    else
    {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Response failed!");
    }
    // 释放资源
    rclcpp::shutdown();
    return 0;
}

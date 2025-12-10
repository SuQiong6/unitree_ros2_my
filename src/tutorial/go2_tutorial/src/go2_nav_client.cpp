/*
    导航客户端

*/

#include "rclcpp/rclcpp.hpp"

class Go2NavClient : public rclcpp::Node
{
public:
    Go2NavClient() : Node("go2_nav_client")
    {
        RCLCPP_INFO(this->get_logger(), "Navigation Action Client Start!");
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2NavClient>());
    rclcpp::shutdown();
}
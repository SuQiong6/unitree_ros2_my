/*
    导航服务端

*/

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "go2_tutorial_inter/action/nav.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "sport_model.hpp"

class Go2NavServer : public rclcpp::Node
{
public:
    Go2NavServer() : Node("go2_nav_server")
    {
        RCLCPP_INFO(this->get_logger(), "Navigation Action Server Start!");
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2NavServer>());
    rclcpp::shutdown();
    return 0;
}
#include "rclcpp/rclcpp.hpp"

class Go2Ctrl : public rclcpp::Node
{
public:
    Go2Ctrl() : Node("go2_ctrl")
    {
        RCLCPP_INFO(this->get_logger(), "Go2 Ctrl node started!");
    }
};

int main(const int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2Ctrl>());
    rclcpp::shutdown();
    return 0;
}

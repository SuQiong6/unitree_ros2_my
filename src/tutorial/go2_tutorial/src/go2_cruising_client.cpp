#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"

class Go2CruisingClient : public rclcpp::Node
{
public:
    Go2CruisingClient() : Node("go2_cruising_client")
    {
        RCLCPP_INFO(this->get_logger(), "Go2 Cruising Client node started!");
    }
};

int main(const int argc, const char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2CruisingClient>());
    rclcpp::shutdown();
    return 0;
}

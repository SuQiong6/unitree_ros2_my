#include "rclcpp/rclcpp.hpp"
#include "unitree_api/msg/request.hpp"
#include "nlohmann/json.hpp"

using namespace std::chrono_literals;

class Go2Avoid : public rclcpp::Node
{
public:
    Go2Avoid() : Node("go2_avoid")
    {
        RCLCPP_INFO(this->get_logger(), "Go2 avoid node started!");
        this->declare_parameter("avoid", false);
        switcher = this->get_parameter("avoid").as_bool();
        avoid_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
    }

private:
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr avoid_pub_;
    bool switcher = false;
    rclcpp::TimerBase::SharedPtr timer_;

    void on_timer()
    {
        unitree_api::msg::Request request;
        request.header.identity.api_id = 2058;
        nlohmann::json js;
        js["data"] = switcher;
        request.parameter = js.dump();
        avoid_pub_->publish(request);
        if (switcher)
        {
            RCLCPP_INFO(this->get_logger(), "Obstacle Avoidance Enabled");
        }
        else
        {
            RCLCPP_INFO(this->get_logger(), "Obstacle Avoidance Disabled");
        }
    }
};

int main(const int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2Avoid>());
    rclcpp::shutdown();
}

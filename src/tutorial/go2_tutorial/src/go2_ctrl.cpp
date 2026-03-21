/*
    需求：以动态调参的方式控制Go2运动
*/
#include "rclcpp/rclcpp.hpp"
#include "unitree_api/msg/request.hpp"
#include "sport_model.hpp"
#include "nlohmann/json.hpp"

using namespace std::chrono_literals;

class Go2Ctrl : public rclcpp::Node
{
public:
    Go2Ctrl() : Node("go2_ctrl")
    {
        RCLCPP_INFO(this->get_logger(), "Go2 Ctrl node started!");
        // 设置参数
        this->declare_parameter("sport_api_id", ROBOT_SPORT_API_ID_BALANCESTAND);
        this->declare_parameter("vx", 0.0);
        this->declare_parameter("vy", 0.0);
        this->declare_parameter("vz", 0.0);
        // 创建发布对象
        req_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
        timer_ = this->create_wall_timer(100ms, std::bind(&Go2Ctrl::on_timer, this));
    }

private:
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr req_pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    // 创建速度指令并发布
    void on_timer()
    {
        // 创建速度指令并发布
        unitree_api::msg::Request request;
        // 获取参数
        auto id = this->get_parameter("sport_api_id").as_int();
        // 设置参数
        request.header.identity.api_id = id; // 运动模式
        if (id == ROBOT_SPORT_API_ID_MOVE)
        {
            nlohmann::json js;
            js["x"] = this->get_parameter("vx").as_double();
            js["y"] = this->get_parameter("vy").as_double();
            js["z"] = this->get_parameter("vz").as_double();
            request.parameter = js.dump();
            req_pub_->publish(request);
        }
    }
};

int main(const int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2Ctrl>());
    rclcpp::shutdown();
    return 0;
}

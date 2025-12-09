#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "dualsense_go2_joy.hpp"
// #include "sport_model.hpp"
#include "unitree_api/msg/request.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nlohmann/json.hpp"
#include <cmath>

#include "../../../tutorial/go2_tutorial/include/sport_model.hpp"


using namespace std::placeholders;

class ControlFeedback : public rclcpp::Node
{
public:
    ControlFeedback() : Node("go2_dualsense")
    {
        RCLCPP_INFO(this->get_logger(), "Dualsense-Go2 Controller Node Start!");
        this->declare_parameter("max_linear_speed", 0.7);
        this->declare_parameter("max_angular_speed", 1.7);
        this->max_linear_speed_ = this->get_parameter("max_linear_speed").as_double();
        this->max_angular_speed_ = this->get_parameter("max_angular_speed").as_double();
        this->joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/joy", 10, std::bind(&ControlFeedback::joy_callback, this, _1));
        this->twist_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
        //this->req_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport_lease/request", 10);
        this->sport_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
    }

private:
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr twist_pub_;
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr sport_pub_;
    float max_linear_speed_ = 0.7;
    float max_angular_speed_ = 1.7;

    bool lease = true;


    template <typename T, size_t N>
    bool isAllZero(const std::array<T, N>& arr)
    {
        return std::all_of(arr.begin(), arr.end(),
                           [](T v) { return v == static_cast<T>(0); });
    }

    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr joy)
    {
        std::array<float, 6> axes;
        std::array<int32_t, 17> buttons;
        axes.fill(0.0f);
        buttons.fill(0);
        // 设置死区
        for (int32_t i = 0; i < 6; i++)
        {
            if (std::abs(joy->axes[i]) > 0.03)
            {
                axes[i] = joy->axes[i];
            }
        }
        // 按键赋值
        for (int32_t i = 0; i < 17; i++)
        {
            buttons[i] = joy->buttons[i];
        }
        // 判断是否全为零
        bool axes_all_zero = isAllZero(axes);
        bool buttons_all_zero = isAllZero(buttons);
        if (axes_all_zero && buttons_all_zero)
        {
            return;
        }
        // 租约请求
        // if (lease)
        // {
        // unitree_api::msg::Request request;
        // request.header.lease.id = 0;
        // this->req_pub_->publish(request);
        // RCLCPP_INFO(this->get_logger(), "Send Lease Request!");
        //   lease = false;
        // }
        // 创建发布消息
        geometry_msgs::msg::Twist twist_requset;
        // 设置速度
        twist_requset.linear.x = axes[DS_JOY_ID_LY] * this->max_linear_speed_;
        twist_requset.linear.y = axes[DS_JOY_ID_LX] * this->max_linear_speed_;
        twist_requset.angular.z = axes[DS_JOY_ID_RX] * this->max_angular_speed_;
        RCLCPP_INFO(this->get_logger(), "Vx: %.2f, Vy: %.2f, Yaw: %.2f", twist_requset.linear.x, twist_requset.linear.y,
                    twist_requset.angular.z);
        // 设置位姿
        // float yaw_speed = std::sqrt(std::pow(axes[DS_JOY_ID_RX], 2) + std::pow(axes[DS_JOY_ID_RY], 2)) *
        //     max_angular_speed_;
        // if (yaw_speed > 0.1)
        // {
        //     unitree_api::msg::Request sport_request;
        //
        //     float target_yaw = std::atan(axes[DS_JOY_ID_RX] / axes[DS_JOY_ID_RY]); // 返回弧度
        //
        //     RCLCPP_INFO(this->get_logger(), "Target Yaw: %.2f", target_yaw);
        //     sport_request.header.identity.api_id = ROBOT_SPORT_API_ID_EULER;
        //     nlohmann::json js;
        //     js["roll"] = 0.0;
        //     js["pitch"] = 0.0;
        //     js["yaw"] = target_yaw;
        //     sport_request.parameter = js.dump();
        // }
        // 键值处理
        if (buttons_all_zero)
        {
            this->twist_pub_->publish(twist_requset);
            return;
        }
        // 线性扳机转触发扳机
        if (std::abs(axes[DS_JOY_ID_L2]) > 0.03)
        {
            axes[DS_JOY_ID_L2] = 1.0;
        }
        if (std::abs(axes[DS_JOY_ID_R2]) > 0.03)
        {
            axes[DS_JOY_ID_R2] = 1.0;
        }
        unitree_api::msg::Request api_request;
        // 阻尼模式
        if (axes[DS_JOY_ID_L2] && buttons[DS_JOY_ID_SQUARE])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_DAMP;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 停止运动
        if (axes[DS_JOY_ID_L2] && buttons[DS_JOY_ID_CROSS])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_STOPMOVE;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 跑步模式
        if (axes[DS_JOY_ID_L2] && buttons[DS_JOY_ID_OPTION])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_SWITCHGAIT;
            nlohmann::json js;
            js["d"] = 2;
            api_request.parameter = js.dump();
            this->sport_pub_->publish(api_request);
            return;
        }
        // 正向爬楼
        if (buttons[DS_JOY_ID_RIGHT] && buttons[DS_JOY_ID_OPTION])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_SWITCHGAIT;
            nlohmann::json js;
            js["d"] = 3;
            api_request.parameter = js.dump();
            this->sport_pub_->publish(api_request);
            return;
        }
        // 逆向爬楼
        if (buttons[DS_JOY_ID_LEFT] && buttons[DS_JOY_ID_OPTION])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_SWITCHGAIT;
            nlohmann::json js;
            js["d"] = 4;
            api_request.parameter = js.dump();
            this->sport_pub_->publish(api_request);
            return;
        }
        // 摔倒后恢复站立
        if (axes[DS_JOY_ID_L2] && buttons[DS_JOY_ID_SQUARE])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_RECOVERYSTAND;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 伸懒腰
        if (axes[DS_JOY_ID_R2] && buttons[DS_JOY_ID_CROSS])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_STRETCH;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 打招呼
        if (axes[DS_JOY_ID_R2] && buttons[DS_JOY_ID_CIRCLE])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_HELLO;
            this->sport_pub_->publish(api_request);
            return;
        }
        return;
    }
};

int main(const int argc, const char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ControlFeedback>());
    rclcpp::shutdown();
    return 0;
}

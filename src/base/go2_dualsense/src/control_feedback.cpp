#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "dualsense_go2_joy.hpp"
#include "unitree_api/msg/request.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nlohmann/json.hpp"
#include "sport_model.hpp"
#include <cmath>

using namespace std::placeholders;
using namespace std::chrono_literals;

class ControlFeedback : public rclcpp::Node
{
public:
    ControlFeedback() : Node("go2_dualsense")
    {
        RCLCPP_INFO(this->get_logger(), "Dualsense-Go2 Controller Node Start!");
        // 参数声明
        this->declare_parameter("max_linear_speed", 0.7);
        this->declare_parameter("max_angular_speed", 1.7);
        this->declare_parameter("cutoff_freq", 2.0);
        // 最大线速度
        this->max_linear_speed_ = this->get_parameter("max_linear_speed").as_double();
        // 最大角速度
        this->max_angular_speed_ = this->get_parameter("max_angular_speed").as_double();
        // 低筒滤波截止频率
        this->cutoff_freq_ = this->get_parameter("cutoff_freq").as_double();
        // 手柄话题订阅器
        this->joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/joy", 10, std::bind(&ControlFeedback::joy_callback, this, _1));
        // cmd_vel机器人速度控制话题发布器
        this->twist_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
        // /api/sport/request高层运动控制话题发布器
        this->sport_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
        // 定时器，周期100ms
        this->timer_ = this->create_wall_timer(100ms, std::bind(&ControlFeedback::on_timer, this));
        // 原始手柄摇杆和扳机数据
        this->raw_axes.fill(0.0f);
        // 滤波后手柄摇杆和扳机数据
        this->filter_axes.fill(0.0f);
        // 手柄按键数据
        this->buttons.fill(0);
        // 滤波器初始化标志
        this->filiter_initialized = false;
        // 计算低通滤波系数alpha
        double dt = 0.1; // 定时器周期100ms
        double tau = 1.0 / (2.0 * M_PI * this->cutoff_freq_);
        this->alpha_ = dt / (tau + dt);
        RCLCPP_INFO(this->get_logger(), "Low-pass alpha = %.4f", this->alpha_);
    }

private:
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr twist_pub_;
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr sport_pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    float max_linear_speed_;
    float max_angular_speed_;
    std::array<float, 6> raw_axes;
    std::array<float, 6> filter_axes;
    std::array<int32_t, 17> buttons;
    bool filiter_initialized;
    double cutoff_freq_;
    double alpha_;

    // 判断数组是否全为零
    template <typename T, size_t N>
    bool isAllZero(const std::array<T, N> &arr)
    {
        return std::all_of(arr.begin(), arr.end(),
                           [](T v)
                           { return v == static_cast<T>(0); });
    }

    // 手柄消息回调函数
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr joy)
    {
        // 设置死区
        for (int32_t i = 0; i < 6; i++)
        {
            if (std::abs(joy->axes[i]) > 0.02)
            {
                this->raw_axes[i] = joy->axes[i];
            }
        }
        // 按键赋值
        for (int32_t i = 0; i < 17; i++)
        {
            this->buttons[i] = joy->buttons[i];
        }
        // 初始化滤波值，防止初始时刻跳变过大
        if (!this->filiter_initialized)
        {
            this->filter_axes = this->raw_axes;
            this->filiter_initialized = true;
        }
        return;
    }

    // 定时器回调函数
    void on_timer()
    {
        // 滤波器未初始化完成，直接返回
        if (!this->filiter_initialized)
        {
            return;
        }
        // 判断手柄原始输入是否全为零
        bool axes_all_zero = this->isAllZero(this->raw_axes);
        bool buttons_all_zero = this->isAllZero(this->buttons);
        if (axes_all_zero && buttons_all_zero)
        {
            return;
        }
        // 低通滤波
        for (int i = 0; i < 6; i++)
        {
            this->filter_axes[i] = this->filter_axes[i] + this->alpha_ * (this->raw_axes[i] - this->filter_axes[i]);
        }
        // 创建发布消息
        geometry_msgs::msg::Twist twist_requset;
        // 设置速度
        twist_requset.linear.x = this->filter_axes[DS_JOY_ID_LY] * this->max_linear_speed_;
        twist_requset.linear.y = this->filter_axes[DS_JOY_ID_LX] * this->max_linear_speed_;
        twist_requset.angular.z = this->filter_axes[DS_JOY_ID_RX] * this->max_angular_speed_;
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
        double L2 = 0;
        double R2 = 0;
        if (std::abs(this->filter_axes[DS_JOY_ID_L2]) > 0.02)
        {
            L2 = 1.0;
        }
        if (std::abs(this->filter_axes[DS_JOY_ID_R2]) > 0.02)
        {
            R2 = 1.0;
        }
        unitree_api::msg::Request api_request;
        // 阻尼模式
        if (L2 && this->buttons[DS_JOY_ID_SQUARE])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_DAMP;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 停止运动
        if (L2 && this->buttons[DS_JOY_ID_CROSS])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_STOPMOVE;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 跑步模式
        if (L2 && this->buttons[DS_JOY_ID_OPTION])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_SWITCHGAIT;
            nlohmann::json js;
            js["d"] = 2;
            api_request.parameter = js.dump();
            this->sport_pub_->publish(api_request);
            return;
        }
        // 正向爬楼
        if (this->buttons[DS_JOY_ID_RIGHT] && this->buttons[DS_JOY_ID_OPTION])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_SWITCHGAIT;
            nlohmann::json js;
            js["d"] = 3;
            api_request.parameter = js.dump();
            this->sport_pub_->publish(api_request);
            return;
        }
        // 逆向爬楼
        if (this->buttons[DS_JOY_ID_LEFT] && this->buttons[DS_JOY_ID_OPTION])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_SWITCHGAIT;
            nlohmann::json js;
            js["d"] = 4;
            api_request.parameter = js.dump();
            this->sport_pub_->publish(api_request);
            return;
        }
        // 摔倒后恢复站立
        if (L2 && this->buttons[DS_JOY_ID_SQUARE])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_RECOVERYSTAND;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 伸懒腰
        if (R2 && this->buttons[DS_JOY_ID_CROSS])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_STRETCH;
            this->sport_pub_->publish(api_request);
            return;
        }
        // 打招呼
        if (R2 && this->buttons[DS_JOY_ID_CIRCLE])
        {
            api_request.header.identity.api_id = ROBOT_SPORT_API_ID_HELLO;
            this->sport_pub_->publish(api_request);
            return;
        }
        return;
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ControlFeedback>());
    rclcpp::shutdown();
    return 0;
}

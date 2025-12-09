#include "rclcpp/rclcpp.hpp"
#include "unitree_go/msg/wireless_controller.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "dualsense_go2_joy.hpp"
#include "unitree_api/msg/request.hpp"

using namespace std::placeholders;

class ControlFeedback : public rclcpp::Node
{
public:
    ControlFeedback() : Node("go2_dualsense")
    {
        RCLCPP_INFO(this->get_logger(), "Dualsense-Go2 Controller Node Start!");
        this->joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/joy", 10, std::bind(&ControlFeedback::joy_callback, this, _1));
        this->ctrl_pub_ = this->create_publisher<unitree_go::msg::WirelessController>("/wirelesscontroller", 10);
        this->req_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport_lease/request", 10);
    }

private:
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    rclcpp::Publisher<unitree_go::msg::WirelessController>::SharedPtr ctrl_pub_;
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr req_pub_;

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
        if (lease)
        {
            unitree_api::msg::Request request;
            request.header.lease.id = 0;
            this->req_pub_->publish(request);
            RCLCPP_INFO(this->get_logger(), "Send Lease Request!");
            lease = false;
        }
        // 线性扳机转触发扳机
        if (!axes[DS_JOY_ID_L2])
        {
            axes[DS_JOY_ID_L2] = 1.0;
        }
        if (!axes[DS_JOY_ID_R2])
        {
            axes[DS_JOY_ID_R2] = 1.0;
        }
        // 创建发布消息
        unitree_go::msg::WirelessController wireless_ctrl_req;
        // 设置轴值
        wireless_ctrl_req.lx = -axes[DS_JOY_ID_LX];
        wireless_ctrl_req.ly = axes[DS_JOY_ID_LY];
        wireless_ctrl_req.rx = -axes[DS_JOY_ID_RX];
        wireless_ctrl_req.ry = axes[DS_JOY_ID_RY];
        RCLCPP_INFO(this->get_logger(), "LX: %.2f, LY: %.2f, RX: %.2f, RY: %.2f", wireless_ctrl_req.lx,
                    wireless_ctrl_req.ly, wireless_ctrl_req.rx, wireless_ctrl_req.ry);
        // 设置键值
        // if (!buttons_all_zero)
        // {
        //
        // }
        // wireless_ctrl_req.keys = 0;
        // int32_t key;
        this->ctrl_pub_->publish(wireless_ctrl_req);
    }
};

int main(const int argc, const char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ControlFeedback>());
    rclcpp::shutdown();
    return 0;
}

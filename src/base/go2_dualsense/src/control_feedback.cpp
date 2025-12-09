#include "rclcpp/rclcpp.hpp"
// #include "unitree_go/msg/wireless_controller.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "dualsense_go2_joy.hpp"
#include "sport_model.hpp"
#include "unitree_api/msg/request.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nlohmann/json.hpp"
#include <cmath>


using namespace std::placeholders;

class ControlFeedback : public rclcpp::Node
{
public:
    ControlFeedback() : Node("go2_dualsense")
    {
        RCLCPP_INFO(this->get_logger(), "Dualsense-Go2 Controller Node Start!");
        this->joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
            "/joy", 10, std::bind(&ControlFeedback::joy_callback, this, _1));
        this->twist_pub_ = this->create_publisher<geomety_msgs/msg/Twist>("cmd_vel", 10);
        //this->req_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport_lease/request", 10);
        this->sport_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
    }

private:
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
    rclcpp::Publisher<geomety_msgs/msg/Twist>::SharedPtr twist_pub_;
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr sport_pub_;
    float max_linear_speed_=1.0;
    float max_angular_speed_=1.0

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
        //if (lease)
        //{
            //unitree_api::msg::Request request;
            //request.header.lease.id = 0;
            //this->req_pub_->publish(request);
            //RCLCPP_INFO(this->get_logger(), "Send Lease Request!");
          //  lease = false;
        //}
        // 线性扳机转触发扳机
        //if (!axes[DS_JOY_ID_L2])
        //{
          //  axes[DS_JOY_ID_L2] = 1.0;
        //}
        //if (!axes[DS_JOY_ID_R2])
        //{
          //  axes[DS_JOY_ID_R2] = 1.0;
        //}
        // 创建发布消息
        // unitree_go::msg::WirelessController wireless_ctrl_req;
        geomety_msgs::msg::Twist twist_requset;
        // 设置速度
        twist_requset.linear.x=axes[DS_JOY_ID_LX]*max_linear_speed_;
        twist_requset.linear.y=axes[DS_JOY_ID_LY]*max_linear_speed_;
        //twist_request.angular.z=axes[DS_JOY_ID_RX]*max_linear_speed_;


        RCLCPP_INFO(this->get_logger(), "Vx: %.2f, Vy: %.2f", twist_requset.linear.x, twist_requset.linear.y);


        // 设置位姿
        yaw_speed=std::sqrt(std::pow(axes[DS_JOY_ID_RX],2)+std::pow(axes[DS_JOY_ID_RY],2))*max_angular_speed_;
        if (yaw_speed>0.1)
        {
            unitree_api::msg::Request sport_request;

            float target_yaw = std::atan(axes[DS_JOY_ID_RX]/axes[DS_JOY_ID_RY]);   // 返回弧度

            RCLCPP_INFO(this->get_logger(),"Target Yaw: %.2f", target_yaw);
            sport_request.header.identity.api_id = ROBOT_SPORT_API_ID_EULER;
            nlohmann::json js;
            js["roll"] = 0.0;
            js["pitch"] = 0.0;
            js["yaw"] = target_yaw;
            sport_request.parameter = js.dump();
        }

        // 设置轴值
       // wireless_ctrl_req.lx = -axes[DS_JOY_ID_LX];
        //wireless_ctrl_req.ly = axes[DS_JOY_ID_LY];
        //wireless_ctrl_req.rx = -axes[DS_JOY_ID_RX];
        //wireless_ctrl_req.ry = axes[DS_JOY_ID_RY];
        // 设置键值
        // if (!buttons_all_zero)
        // {
        //
        // }
        // wireless_ctrl_req.keys = 0;
        // int32_t key;
        this->twist_pub_->publish(twist_requset);
        this->req_pub_->publish(sport_request);
    }
};

int main(const int argc, const char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ControlFeedback>());
    rclcpp::shutdown();
    return 0;
}

/*
    需求：处理客户端提交的数据(0/非0)
        1. 如果是0，停止巡航；否则开始巡航
        2. 不管提交任何数据，都需要响应机器人的位置信息
    流程：
        1. 创建服务端；
        2. 回调函数处理请求，分情况处理(控制机器人巡航)，最后响应结果；
*/

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "go2_tutorial_inter/srv/cruising.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "sport_model.hpp"

using namespace std::placeholders;
using namespace std::chrono_literals;

class Go2CruisingServer : public rclcpp::Node
{
public:
    Go2CruisingServer() : Node("go2_cruising_server")
    {
        RCLCPP_INFO(this->get_logger(), "Go2 Cruising Server node started!");
        // 设置参数
        this->declare_parameter("vx", 0.3);
        this->declare_parameter("vy", 0.0);
        this->declare_parameter("vz", 0.5);
        // 创建服务端
        this->cru_srv_ = this->create_service<go2_tutorial_inter::srv::Cruising>(
            "cruising", std::bind(&Go2CruisingServer::cru_cb, this, _1, _2));
        // 通过订阅里程计获取机器人的位置信息
        this->odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "odom", 10, std::bind(&Go2CruisingServer::odom_cb, this, _1));
        // 创建远程参数客户端
        this->param_client_ = std::make_shared<rclcpp::AsyncParametersClient>(this, "go2_twist_bridge");
        // 参数客户端连接到参数服务端节点
        while (!this->param_client_->wait_for_service(1s))
        {
            // 防止进入死循环，按Ctrl+C退出
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the service. Exiting.");
                return;
            }
            RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Parameter Server connecting...");
        }
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Successfully connected to parameter server!");
    }

private:
    rclcpp::AsyncParametersClient::SharedPtr param_client_;                 // 参数客户端
    rclcpp::Service<go2_tutorial_inter::srv::Cruising>::SharedPtr cru_srv_; // 服务器
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;     // 里程计订阅器
    geometry_msgs::msg::Point current_point_;                               // 机器人的当前位置

    void cru_cb(const go2_tutorial_inter::srv::Cruising_Request::SharedPtr request,
                const go2_tutorial_inter::srv::Cruising_Response::SharedPtr response)
    {
        // 1. 处理请求
        auto flag = request->flag;
        // 向参数服务端节点go2_ctrl注入参数，如果为0，则停止巡航，否则开始巡航
        int32_t api_id = ROBOT_SPORT_API_ID_STOPMOVE;
        if (flag != 0)
        {
            RCLCPP_INFO(this->get_logger(), "Start Cruising...");
            api_id = ROBOT_SPORT_API_ID_MOVE;
        }
        else
        {
            RCLCPP_INFO(this->get_logger(), "Stop Cruising!");
            api_id = ROBOT_SPORT_API_ID_STOPMOVE;
        }
        this->param_client_->set_parameters({
            rclcpp::Parameter("sport_api_id", api_id),
            this->get_parameter("vx"),
            this->get_parameter("vy"),
            this->get_parameter("vz"),

        });
        // 2. 生成响应
        response->point = this->current_point_;
    }

    void odom_cb(const nav_msgs::msg::Odometry::SharedPtr odom)
    {
        this->current_point_ = odom->pose.pose.position;
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Go2CruisingServer>());
    rclcpp::shutdown();
}

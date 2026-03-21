/*
    导航客户端
    需求：客户端发送数据到服务端，并处理服务端的响应结果
    流程
        1. 判断程序执行时参数是否合法;
        2. 初始化ROS2;
        3. 创建action客户端对象;
        4. 连接服务端;
        5. 连接成功后发送请求数据，并处理响应结果；连接失败则报错退出;
        6. 调用spin函数，传入节点对象指针;
        7. 释放资源。
*/

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "go2_tutorial_inter/action/nav.hpp"
#include "geometry_msgs/msg/pose.hpp"
#include "rcl_interfaces/msg/parameter_event.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "math_compute/euler_quaternion.hpp"

using namespace std::chrono_literals;
using namespace std::placeholders;

class Go2NavClient : public rclcpp::Node
{
public:
    Go2NavClient(const rclcpp::NodeOptions &options = rclcpp::NodeOptions()) : Node("go2_nav_client", options)
    {
        RCLCPP_INFO(this->get_logger(), "Navigation Action Client Start!");
        // 参数声明
        this->declare_parameter<double>("goal_x", 0.0);
        this->declare_parameter<double>("goal_y", 0.0);
        this->declare_parameter<double>("goal_yaw", 0.0);
        this->declare_parameter<bool>("start_move", false);
        // 初始化参数修改标志位
        this->goal_x_modified_ = false;
        this->goal_y_modified_ = false;
        this->goal_yaw_modified_ = false;
        // 初始化运动标志位
        this->moving_ = false;
        // 创建参数事件订阅器，监听参数变化
        this->param_event_sub_ = this->create_subscription<rcl_interfaces::msg::ParameterEvent>(
            "/parameter_events", 10, std::bind(&Go2NavClient::param_event_callback, this, _1));
        // 创建定时器，监听参数变化，并向服务端发送请求
        this->timer_ = this->create_wall_timer(100ms, std::bind(&Go2NavClient::on_timer, this));
        // 创建action客户端
        this->action_client_ = rclcpp_action::create_client<go2_tutorial_inter::action::Nav>(this, "/nav");
        // 创建里程计订阅器
        this->odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>("odom", 10, std::bind(&Go2NavClient::odom_cb, this, _1));
    }
    bool connetc_server()
    {
        while (!this->action_client_->wait_for_action_server(3s))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), " Interrupted while waiting for the action server. Exiting.");
                return false;
            }
            RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Action server connecting...");
        }
        return true;
    }
    ~Go2NavClient()
    {
        RCLCPP_WARN(this->get_logger(), "Navigation Action Client Stop!");
        this->action_client_->async_cancel_all_goals();
    }

private:
    double goal_yaw_;
    bool moving_;
    bool goal_x_modified_;
    bool goal_y_modified_;
    bool goal_yaw_modified_;
    rclcpp_action::Client<go2_tutorial_inter::action::Nav>::SharedPtr action_client_;
    rclcpp::Subscription<rcl_interfaces::msg::ParameterEvent>::SharedPtr param_event_sub_;
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    geometry_msgs::msg::Pose current_pose_;
    // 定时器回调函数(判断参数变化并发送请求)
    void on_timer()
    {
        if (!this->isSetGoal())
        {
            return;
        }
        // TODO: 判断目标点合法性
        // 发送导航请求
        this->send_request();
        // 重置运动标志位，避免重复发送请求
        this->moving_ = true;
    }
    // 里程计回调函数(获取当前偏航角)
    void odom_cb(nav_msgs::msg::Odometry::SharedPtr msg)
    {
        this->current_pose_ = msg->pose.pose;
        return;
    }
    void send_request()
    {
        // 结合当前四元数计算目标偏航角
        auto [roll, pitch, yaw] = math_compute::EulerQuaternion::getEulerFromQuat(this->current_pose_.orientation.x,
                                                                                  this->current_pose_.orientation.y,
                                                                                  this->current_pose_.orientation.z,
                                                                                  this->current_pose_.orientation.w);
        yaw = this->get_parameter("goal_yaw").as_double();
        auto q = math_compute::EulerQuaternion::getQuatFromEuler(roll, pitch, yaw);
        // 组织目标请求
        go2_tutorial_inter::action::Nav::Goal goal;
        goal.goal.position.x = this->get_parameter("goal_x").as_double();
        goal.goal.position.y = this->get_parameter("goal_y").as_double();
        goal.goal.orientation = q;
        // 设置options
        rclcpp_action::Client<go2_tutorial_inter::action::Nav>::SendGoalOptions options;
        // 目标值回调函数
        options.goal_response_callback = std::bind(&Go2NavClient::goal_response_callback, this, _1);
        // 连续反馈回调函数
        options.feedback_callback = std::bind(&Go2NavClient::feedback_callback, this, _1, _2);
        // 最终响应回调函数
        options.result_callback = std::bind(&Go2NavClient::result_callback, this, _1);
        // 发送请求
        this->action_client_->async_send_goal(goal, options);
        // 处理响应结果
    }
    // 目标值回调函数
    void goal_response_callback(std::shared_ptr<rclcpp_action::ClientGoalHandle<go2_tutorial_inter::action::Nav>> goal_handle)
    {
        // 如果目标被接受，goal_handle则不为空指针
        if (goal_handle)
        {
            RCLCPP_INFO(this->get_logger(), "Goal accepted by server, waiting for result");
        }
        else
        {
            RCLCPP_ERROR(this->get_logger(), "Goal rejected by server");
        }
        return;
    }
    // 连续反馈回调函数
    void feedback_callback(rclcpp_action::ClientGoalHandle<go2_tutorial_inter::action::Nav>::SharedPtr goal_handle,
                           const std::shared_ptr<const go2_tutorial_inter::action::Nav::Feedback> feedback)
    {
        (void)goal_handle;
        RCLCPP_INFO(this->get_logger(), "Remaining distance = %.2f, yaw_err = %.2f", feedback->remaining_distance, feedback->remaining_yaw_error);
    }
    // 最终结果回调函数
    void result_callback(const rclcpp_action::ClientGoalHandle<go2_tutorial_inter::action::Nav>::WrappedResult &result)
    {
        switch (result.code)
        {
        case rclcpp_action::ResultCode::SUCCEEDED:
        {
            auto [roll, pitch, yaw] = math_compute::EulerQuaternion::getEulerFromQuat(
                result.result->final_pos.orientation.x,
                result.result->final_pos.orientation.y,
                result.result->final_pos.orientation.z,
                result.result->final_pos.orientation.w);
            RCLCPP_INFO(this->get_logger(), "Final Pose: (x: %.2f, y: %.2f, yaw: %.2f)",
                        result.result->final_pos.position.x, result.result->final_pos.position.y, yaw);
            this->reset();
            break;
        }
        case rclcpp_action::ResultCode::CANCELED:
            RCLCPP_WARN(this->get_logger(), "Goal was canceled");
            break;
        default:
            RCLCPP_ERROR(this->get_logger(), "Goal failed with code: %d", static_cast<int>(result.code));
            break;
        }
    }
    // 参数事件回调函数
    void param_event_callback(const rcl_interfaces::msg::ParameterEvent::SharedPtr event)
    {
        // 过滤不是当前节点的参数变化事件
        if (event->node != this->get_fully_qualified_name())
        {
            return;
        }
        for (const auto &p : event->changed_parameters)
        {
            // 获取参数名
            const std::string &param_name = p.name;
            // 根据参数名设置对应的修改标志位
            if (param_name == "goal_x")
            {
                double v = p.value.double_value;
                RCLCPP_INFO(this->get_logger(), "[param] goal_x changed to %f", v);
                goal_x_modified_ = true;
            }
            else if (param_name == "goal_y")
            {
                double v = p.value.double_value;
                RCLCPP_INFO(this->get_logger(), "[param] goal_y changed to %f", v);
                goal_y_modified_ = true;
            }
            else if (param_name == "goal_yaw")
            {
                double v = p.value.double_value;
                RCLCPP_INFO(this->get_logger(), "[param] goal_yaw changed to %f", v);
                goal_yaw_modified_ = true;
            }
        }
    }
    void reset()
    {
        this->goal_x_modified_ = false;
        this->goal_y_modified_ = false;
        this->goal_yaw_modified_ = false;
        this->moving_ = false;
    }
    bool isSetGoal()
    {
        if (!this->get_parameter("start_move").as_bool())
        {
            return false;
        }
        // 机器人开始运动标志，避免重复发送请求
        if (this->moving_)
        {
            return false;
        }
        // 检测到目标参数有修改，才发送请求
        if (!(this->goal_x_modified_ || this->goal_y_modified_ || this->goal_yaw_modified_))
        {
            return false;
        }
        // 所有条件满足，返回true
        return true;
    }
};

int main(const int argc, const char **argv)
{
    rclcpp::init(argc, argv);
    // 创建客户端对象
    auto nav_client = std::make_shared<Go2NavClient>();
    // 连接服务端
    if (!nav_client->connetc_server())
    {
        RCLCPP_ERROR(nav_client->get_logger(), "Failed to connect to server!");
        return 1;
    }
    // 进入循环等待响应
    rclcpp::spin(nav_client);
    // 释放资源
    rclcpp::shutdown();
}
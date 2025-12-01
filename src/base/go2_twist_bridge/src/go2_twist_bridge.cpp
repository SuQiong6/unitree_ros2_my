#include "rclcpp/rclcpp.hpp"
#include "unitree_api/msg/request.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sport_mode.hpp"
#include "nlohmann/json.hpp"

using namespace std::placeholders;

class Twist2Request : public rclcpp::Node
{
public:
    Twist2Request() : Node("twist2request_node")
    {
    }
};

int main(int argc, char** argv)
{
    // 2. 初始化ROS2客户端
    rclcpp::init(argc, argv);
    // 4. 调用spin函数，并传入节点对象指针
    rclcpp::spin(std::make_shared<Twist2Request>());
    // 5. 资源释放
    rclcpp::shutdown();
    return 0;
}

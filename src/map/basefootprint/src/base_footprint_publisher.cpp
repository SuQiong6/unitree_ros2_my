#include <chrono>
#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_ros/transform_broadcaster.h"
#include "tf2/utils.h"
#include "tf2/LinearMath/Matrix3x3.h"
#include "tf2/LinearMath/Quaternion.h"
#include "geometry_msgs/msg/transform_stamped.hpp"

using namespace std::chrono_literals;

class BaseFootprintPublisher : public rclcpp::Node
{
public:
  BaseFootprintPublisher()
      : Node("base_footprint_publisher"),
        tf_buffer_(this->get_clock()),
        tf_listener_(tf_buffer_),
        tf_broadcaster_(std::make_shared<tf2_ros::TransformBroadcaster>(this))
  {
    parent_frame_ = this->declare_parameter<std::string>("parent_frame", "odom");
    base_frame_ = this->declare_parameter<std::string>("base_frame", "base");
    footprint_frame_ = this->declare_parameter<std::string>("footprint_frame", "base_footprint");
    publish_rate_hz_ = this->declare_parameter<double>("publish_rate_hz", 50.0);
    // tf_timeout_sec_ = this->declare_parameter<double>("tf_timeout_sec", 0.02);
    tf_timeout_sec_ = this->declare_parameter<double>("tf_timeout_sec", 0.05);
    use_latest_tf_ = this->declare_parameter<bool>("use_latest_tf", true);

    if (publish_rate_hz_ <= 0.0)
      publish_rate_hz_ = 50.0;

    auto period = std::chrono::duration<double>(1.0 / publish_rate_hz_);
    timer_ = this->create_wall_timer(
        std::chrono::duration_cast<std::chrono::nanoseconds>(period),
        std::bind(&BaseFootprintPublisher::onTimer, this));

    RCLCPP_INFO(
        this->get_logger(),
        "Publishing %s -> %s from %s -> %s (rate=%.1fHz)",
        parent_frame_.c_str(), footprint_frame_.c_str(),
        parent_frame_.c_str(), base_frame_.c_str(),
        publish_rate_hz_);
  }

private:
  void onTimer()
  {
    geometry_msgs::msg::TransformStamped tf_parent_base;

    try
    {
      // 取最新TF
      if (use_latest_tf_)
      {
        tf_parent_base = tf_buffer_.lookupTransform(
            parent_frame_, base_frame_,
            tf2::TimePointZero,
            tf2::durationFromSec(tf_timeout_sec_));
      }
      else
      {
        // 使用当前时间
        tf_parent_base = tf_buffer_.lookupTransform(
            parent_frame_, base_frame_,
            tf2_ros::fromRclcpp(this->now()),
            tf2::durationFromSec(tf_timeout_sec_));
      }
    }
    catch (const tf2::TransformException &ex)
    {
      RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 2000,
                           "TF lookup failed (%s -> %s): %s",
                           parent_frame_.c_str(), base_frame_.c_str(), ex.what());
      return;
    }

    // 从parent->base的旋转中提取yaw
    const auto &qmsg = tf_parent_base.transform.rotation;
    tf2::Quaternion q_from_tf(qmsg.x, qmsg.y, qmsg.z, qmsg.w);
    double roll, pitch, yaw;
    tf2::Matrix3x3(q_from_tf).getRPY(roll, pitch, yaw);

    // 发布 parent->base_footprint：x/y/yaw来自base，z/roll/pitch=0
    geometry_msgs::msg::TransformStamped tf_parent_footprint;
    // tf_parent_footprint.header.stamp = this->now();
    tf_parent_footprint.header.stamp = tf_parent_base.header.stamp;
    tf_parent_footprint.header.frame_id = parent_frame_;
    tf_parent_footprint.child_frame_id = footprint_frame_;

    tf_parent_footprint.transform.translation.x = tf_parent_base.transform.translation.x;
    tf_parent_footprint.transform.translation.y = tf_parent_base.transform.translation.y;
    tf_parent_footprint.transform.translation.z = 0.0;

    tf2::Quaternion q_yaw;
    q_yaw.setRPY(0.0, 0.0, yaw);
    tf_parent_footprint.transform.rotation.x = q_yaw.x();
    tf_parent_footprint.transform.rotation.y = q_yaw.y();
    tf_parent_footprint.transform.rotation.z = q_yaw.z();
    tf_parent_footprint.transform.rotation.w = q_yaw.w();

    tf_broadcaster_->sendTransform(tf_parent_footprint);
  }

  // params
  std::string parent_frame_;
  std::string base_frame_;
  std::string footprint_frame_;
  double publish_rate_hz_{50.0};
  double tf_timeout_sec_{0.02};
  bool use_latest_tf_{true};

  // tf
  tf2_ros::Buffer tf_buffer_;
  tf2_ros::TransformListener tf_listener_;
  std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;

  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<BaseFootprintPublisher>());
  rclcpp::shutdown();
  return 0;
}

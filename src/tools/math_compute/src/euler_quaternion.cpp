#include "math_compute/euler_quaternion.hpp"

namespace math_compute
{
    std::tuple<double, double, double> EulerQuaternion::getEulerFromQuat(double x, double y, double z, double w)
    {
        tf2::Quaternion q(x, y, z, w);
        double roll, pitch, yaw;
        tf2::Matrix3x3(q).getRPY(roll, pitch, yaw);
        return {roll, pitch, yaw};
    }
    geometry_msgs::msg::Quaternion EulerQuaternion::getQuatFromEuler(double roll, double pitch, double yaw)
    {
        tf2::Quaternion q;
        q.setRPY(roll, pitch, yaw);
        geometry_msgs::msg::Quaternion quat_msg;
        quat_msg.x = q.x();
        quat_msg.y = q.y();
        quat_msg.z = q.z();
        quat_msg.w = q.w();
        return quat_msg;
    }
}
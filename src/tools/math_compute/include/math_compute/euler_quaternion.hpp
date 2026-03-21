#ifndef _EULER_QUATERNION_HPP_
#define _EULER_QUATERNION_HPP_
#include <tuple>
#include "geometry_msgs/msg/pose.hpp"
#include "tf2/LinearMath/Quaternion.hpp"
#include "tf2/LinearMath/Matrix3x3.hpp"
namespace math_compute
{
    class EulerQuaternion
    {
    public:
        /*
            从四元数计算欧拉角

            传入参数：四元数的x, y, z, w分量
            返回值：包含roll, pitch, yaw的元组
        */
        static std::tuple<double, double, double> getEulerFromQuat(double x, double y, double z, double w);

        /*
            从欧拉角计算四元数

            传入参数：roll, pitch, yaw
            返回值：geometry_msgs::msg::Quaternion类型的四元数
        */
        static geometry_msgs::msg::Quaternion getQuatFromEuler(double roll, double pitch, double yaw);
    };
}

#endif // EULER_QUATERNION_HPP

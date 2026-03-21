#ifndef _DISTANCE_ANGLE_COMPUTE_HPP_
#define _DISTANCE_ANGLE_COMPUTE_HPP_

#include <cmath>
#include "geometry_msgs/msg/pose.hpp"

namespace math_compute
{
    class DistanceAngleCompute
    {
    public:
        /*
            归一化角度到[-pi, pi]

            传入参数：角度值a（弧度制）
            返回值：归一化后的角度值(double类型)
        */
        static double normAngle(double a);

        /*
            计算两点间平面距离

            传入参数：起始点start_position和目标点goal_position（geometry_msgs::msg::Point类型）
            返回值：两点间的平面距离（float类型）
        */
        static float compute_distance(const geometry_msgs::msg::Point start_position, const geometry_msgs::msg::Point goal_position);
    };
}

#endif // _DISTANCE_ANGLE_HPP_
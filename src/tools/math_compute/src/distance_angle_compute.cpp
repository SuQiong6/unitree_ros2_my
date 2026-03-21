#include "math_compute/distance_angle_compute.hpp"

namespace math_compute
{
    double DistanceAngleCompute::normAngle(double a)
    {
        while (a > M_PI)
            a -= 2.0 * M_PI;
        while (a < -M_PI)
            a += 2.0 * M_PI;
        return a;
    }
    float DistanceAngleCompute::compute_distance(const geometry_msgs::msg::Point start_position, const geometry_msgs::msg::Point goal_position)
    {
        float dx = goal_position.x - start_position.x;
        float dy = goal_position.y - start_position.y;
        return std::sqrt(dx * dx + dy * dy);
    }
}
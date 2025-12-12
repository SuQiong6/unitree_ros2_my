#ifndef _TOOLS_
#define _TOOLS_

#include <string>
#include <rclcpp/rclcpp.hpp>
#include "geometry_msgs/msg/pose.hpp"
#include "tf2/LinearMath/Quaternion.hpp"
#include "tf2/LinearMath/Matrix3x3.hpp"

#pragma pack(1)

namespace tools
{
    struct PID
    {
        double kp; // 比例(快速响应，但会有稳态误差)
        double ki; // 积分(防止速度过小导致无法到达目标，但是过大会导致超调和震荡)
        double kd; // 微分(防止超调和震荡，但会放大噪声)
        double integral = 0.0;
        double prev_error = 0.0;
        bool has_prev = false;
        double i_min = -1e3;
        double i_max = 1e3;
        double output_min = 0.0; // 最小输出绝对值
        double output_max = 1.0; // 最大输出绝对值
        double compute(double error, double dt)
        {
            if (dt <= 0.0)
            {
                dt = 1e-3; // 防止间隔时间为0或负数
            }
            // 限制积分
            integral += error * dt;
            if (integral > i_max)
                integral = i_max;
            if (integral < i_min)
                integral = i_min;
            // 计算微分
            double derivative = 0.0;
            if (has_prev)
            {
                derivative = (error - prev_error) / dt;
            }
            else
            {
                derivative = 0.0;
                has_prev = true;
            }
            prev_error = error;
            // PID控制器输出(包含正负)
            double u = kp * error + ki * integral + kd * derivative;
            if (u == 0.0)
            {
                return 0.0;
            }
            // 记录输出正负号
            double sign = (u > 0.0) ? 1.0 : -1.0;
            // 限幅输出绝对值
            double mag = std::abs(u);
            if (mag > output_max)
            {
                mag = output_max;
            }
            if (mag < output_min)
            {
                mag = output_min;
            }
            // 返回带符号的限值输出
            return sign * mag;
        }
        void reset()
        {
            integral = 0.0;
            prev_error = 0.0;
            has_prev = false;
        }
    };

    // 从四元数计算欧拉角
    inline std::tuple<double, double, double> getEulerFromQuat(double x, double y, double z, double w)
    {
        tf2::Quaternion q(x, y, z, w);
        double roll, pitch, yaw;
        tf2::Matrix3x3(q).getRPY(roll, pitch, yaw);
        return {roll, pitch, yaw};
    }
    // 从欧拉角计算四元数
    inline geometry_msgs::msg::Quaternion getQuatFromEuler(double roll, double pitch, double yaw)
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
    // 归一化角度到[-pi, pi]
    inline double normAngle(double a)
    {
        while (a > M_PI)
            a -= 2.0 * M_PI;
        while (a < -M_PI)
            a += 2.0 * M_PI;
        return a;
    }
    // 计算两点间平面距离
    // TODO: 后续可扩展为三维距离计算
    inline float compute_distance(const geometry_msgs::msg::Point start_position, const geometry_msgs::msg::Point goal_position)
    {
        float dx = goal_position.x - start_position.x;
        float dy = goal_position.y - start_position.y;
        // float dz = goal_position.z - start_position.z;
        return std::sqrt(dx * dx + dy * dy);
    }
}

#endif
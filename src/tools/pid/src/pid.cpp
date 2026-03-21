#include "pid/pid.hpp"
namespace pid
{
  PID::PID() : kp(0.0), ki(0.0), kd(0.0), integral(0.0), prev_error(0.0), has_prev(false),
               i_min(-1e3), i_max(1e3), output_min(0.0), output_max(1.0)
  {
  }
  double PID::compute(double error, double dt)
  {
    if (dt <= 0.0)
    {
      dt = 1e-3; // 防止间隔时间为0或负数
    }
    // 限制积分
    this->integral += error * dt;
    if (this->integral > this->i_max)
      this->integral = this->i_max;
    if (this->integral < this->i_min)
      this->integral = this->i_min;
    // 计算微分
    double derivative = 0.0;
    if (this->has_prev)
    {
      derivative = (error - this->prev_error) / dt;
    }
    else
    {
      derivative = 0.0;
      this->has_prev = true;
    }
    this->prev_error = error;
    // PID控制器输出(包含正负)
    double u = this->kp * error + this->ki * this->integral + this->kd * derivative;
    if (u == 0.0)
    {
      return 0.0;
    }
    // 记录输出正负号
    double sign = (u > 0.0) ? 1.0 : -1.0;
    // 限幅输出绝对值
    double mag = std::abs(u);
    if (mag > this->output_max)
    {
      mag = this->output_max;
    }
    if (mag < this->output_min)
    {
      mag = this->output_min;
    }
    // 返回带符号的限值输出
    return sign * mag;
  }
  void PID::reset()
  {
    this->integral = 0.0;
    this->prev_error = 0.0;
    this->has_prev = false;
  }
}

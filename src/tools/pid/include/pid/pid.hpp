#ifndef _TOOLS_
#define _TOOLS_

#include <cmath>

#pragma pack(1)

namespace pid
{
    /*
        PID控制器:

        需设置参数：
            kp: 比例系数(快速响应，但过大会导致稳态误差)
            ki: 积分系数(防止输出过小导致无法到达稳定目标，但过大会导致超调和震荡)
            kd: 微分系数(防止超调和震荡，但过大会放大噪声)
            i_min, i_max: 积分限幅(绝对值)
            output_min, output_max: 输出限幅(绝对值)
        结构体方法：
            compute(error, dt): 计算PID输出，传入当前误差和时间间隔，返回控制输出
            reset(): 重置积分和历史误差
    */
    class PID
    {
    public:
        PID();
        double kp; // 比例
        double ki; // 积分
        double kd; // 微分
        double integral = 0.0;
        double prev_error = 0.0;
        bool has_prev = false;
        double i_min = -1e3;
        double i_max = 1e3;
        double output_min = 0.0;                 // 最小输出绝对值
        double output_max = 1.0;                 // 最大输出绝对值
        double compute(double error, double dt); // 计算PID输出
        void reset();                            // 重置积分和历史误差
    };
}

#endif // TOOLS
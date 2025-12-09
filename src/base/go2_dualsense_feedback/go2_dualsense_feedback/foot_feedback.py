import math
import rclpy
from rclpy.node import Node
from unitree_go.msg import LowState
from pydualsense import pydualsense, TriggerModes


class FootFeedback(Node):
    def __init__(self, dualsense: pydualsense):
        super().__init__("foot_feedback")
        self.get_logger().info("Foot feedback node started!")
        # 参数声明
        self.declare_parameter("timer_freq", 10)
        self.declare_parameter("max_force", 100.0)
        self.declare_parameter("cutoff_freq", 2.0)
        self.declare_parameter("start_segment", 3)
        # 定时器频率
        self.timer_freq = self.get_parameter("timer_freq").value
        # 最大足端力
        self.max_force = self.get_parameter("max_force").value
        # 截止频率
        self.cutoff_freq = self.get_parameter("cutoff_freq").value
        # 扳机反馈起始位置
        self.start_segment = self.get_parameter("start_segment").value
        # 订阅LowState消息
        self.state_sub = self.create_subscription(LowState, "/lf/lowstate", self.state_callback, 10)
        # dualsense对象
        self.ds = dualsense
        # 定时器
        self.timer = self.create_timer(self.timer_freq, self.on_timer)
        # 原始足端力
        self.raw_foot_force = [0, 0, 0, 0]
        # 滤波后足端力
        self.filter_foot_force = [0, 0, 0, 0]
        # 滤波初始化标志
        self.filter_initilized = False
        # 低通滤波参数
        self.dt = 1.0 / self.timer_freq  # 时间间隔
        fc = 2.0  # 截止频率
        tau = 1.0 / (2.0 * math.pi * self.cutoff_freq)  # 时间常数
        self.alpha = self.dt / (tau + self.dt)  # 滤波系数
        self.get_logger().info(f"Low-pass alpha = {self.alpha:.3f}")

    def state_callback(self, state: LowState) -> None:
        # 获取足端力原始数据
        for i in range(len(self.raw_foot_force)):
            self.raw_foot_force[i] = state.footForce[i]
        if any(force < 0 for force in self.raw_foot_force):
            return None

        # 初始化滤波值，防止初始时刻跳变过大
        if not self.filter_initilized:
            self.filter_foot_force = self.raw_foot_force.copy()
            self.filter_initilized = True
        return None

    def on_timer(self) -> None:
        if not self.filter_initilized:
            return None
        # 低通滤波
        for i in range(len(self.raw_foot_force)):
            x = self.raw_foot_force[i]
            y_prev = self.filter_foot_force[i]
            y = y_prev + self.alpha * (x - y_prev)
            self.filter_foot_force[i] = y

        # Dualsense扳机反馈力映射
        front_left_force = self.filter_foot_force[0]
        front_right_force = self.filter_foot_force[1]
        # 力度截断
        front_left_force_clamped = max(0.0, min(front_left_force, self.max_force))
        front_right_force_clamped = max(0.0, min(front_right_force, self.max_force))
        # 归一化
        left_trigger_strength = front_left_force_clamped / self.max_force
        right_trigger_strength = front_right_force_clamped / self.max_force
        # 反馈力映射
        left_trigger_force = 255 * left_trigger_strength
        right_trigger_force = 255 * right_trigger_strength
        # 设置扳机反馈力
        self.ds.triggerL.setForce(self.start_segment, left_trigger_force)  # 参数1：起始位置(0-9)，参数2：力度(0-255)
        self.ds.triggerR.setForce(self.start_segment, right_trigger_force)  # 参数1：起始位置(0-9)，参数2：力度(0-255)
        self.get_logger().debug(
            f"raw={self.raw_foot_force}, filtered={self.filter_foot_force},\n "
            f"front_left_force={front_left_force:.1f}, strength={left_trigger_strength:.2f}\n"
            f"front_right_force={front_right_force:.1f}, strength={right_trigger_strength:.2f}\n"
            f"feedbackL={left_trigger_force}, feedbackR={right_trigger_force}\n"
            f"------------------------------------"
        )
        return None


def main():
    # dualsense驱动初始化
    dualsense = pydualsense()
    dualsense.init()
    # 设置自适应板机模式
    dualsense.triggerL.setMode(TriggerModes.Rigid)
    dualsense.triggerR.setMode(TriggerModes.Rigid)
    # ROS2节点启动
    rclpy.init()
    rclpy.spin(FootFeedback(dualsense))
    rclpy.shutdown()
    # 关闭自适应板机
    dualsense.triggerL.setMode(TriggerModes.Off)
    dualsense.triggerR.setMode(TriggerModes.Off)


if __name__ == '__main__':
    main()

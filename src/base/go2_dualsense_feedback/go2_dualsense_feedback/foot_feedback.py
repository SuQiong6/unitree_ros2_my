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
        self.declare_parameter("max_force", 60.0)
        self.declare_parameter("cutoff_freq", 2.0)
        self.declare_parameter("start_segment", 2)
        # 定时器频率
        self.timer_freq = self.get_parameter("timer_freq").value
        # 最大足端力
        self.max_force = self.get_parameter("max_force").value
        # 截止频率
        self.cutoff_freq = self.get_parameter("cutoff_freq").value
        # 扳机反馈起始位置
        self.start_segment = self.get_parameter("start_segment").value
        # 订阅LowState消息
        self.state_sub = self.create_subscription(
            LowState, "/lf/lowstate", self.state_callback, 10
        )
        # dualsense对象
        self.ds = dualsense
        # 定时器
        self.timer = self.create_timer(1.0 / self.timer_freq, self.on_timer)
        # 原始足端力
        self.raw_foot_force = [0, 0, 0, 0]
        # 滤波后足端力
        self.filter_foot_force = [0, 0, 0, 0]
        # 滤波初始化标志
        self.filter_initilized = False
        # 低通滤波参数
        dt = 1.0 / self.timer_freq  # 时间间隔
        tau = 1.0 / (2.0 * math.pi * self.cutoff_freq)  # 时间常数
        self.alpha = dt / (tau + dt)  # 滤波系数
        self.get_logger().info(f"Low-pass alpha = {self.alpha:.3f}")

    def state_callback(self, state: LowState) -> None:
        # 获取足端力原始数据
        for i in range(len(self.raw_foot_force)):
            self.raw_foot_force[i] = state.foot_force[i]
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
            self.filter_foot_force[i] = self.filter_foot_force[i] + self.alpha * (
                self.raw_foot_force[i] - self.filter_foot_force[i]
            )

        # Dualsense扳机反馈力映射
        front_right_force = self.filter_foot_force[0]
        front_left_force = self.filter_foot_force[1]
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
        self.ds.triggerL.setForce(
            self.start_segment, int(left_trigger_force)
        )  # 参数1：起始位置(0-9)，参数2：力度(0-255)
        self.ds.triggerR.setForce(
            self.start_segment, int(right_trigger_force)
        )  # 参数1：起始位置(0-9)，参数2：力度(0-255)
        self.get_logger().info(
            f"raw={self.raw_foot_force}, filtered={self.filter_foot_force},\n "
            f"front_left_force={front_left_force:.1f}, strength={left_trigger_strength:.2f}\n"
            f"front_right_force={front_right_force:.1f}, strength={right_trigger_strength:.2f}\n"
            f"feedbackL={left_trigger_force}, feedbackR={right_trigger_force}\n"
            f"------------------------------------"
        )
        return None


def main():
    dualsense = None
    node = None
    try:
        # dualsense驱动初始化
        dualsense = pydualsense()
        dualsense.init()
        # 设置自适应板机模式
        dualsense.triggerL.setMode(TriggerModes.Rigid)
        dualsense.triggerR.setMode(TriggerModes.Rigid)
        # ROS2节点启动
        rclpy.init()
        node = FootFeedback(dualsense)
        rclpy.spin(node)
    except KeyboardInterrupt:
        # 手动 Ctrl+C，正常退出，不用报错
        pass
    finally:
        # 停止自适应扳机，避免手柄卡在某种模式
        if dualsense is not None:
            try:
                dualsense.triggerL.setMode(TriggerModes.Off)
                dualsense.triggerR.setMode(TriggerModes.Off)
            except Exception as e:
                print(f"[WARN] Clear DualSense error: {e}")
        if node is not None:
            try:
                node.destroy_node()
            except Exception as e:
                print(f"[WARN] Destroy foot_feedback node error: {e}")
        # 关闭ROS2节点
        try:
            rclpy.shutdown()
        except Exception as e:
            print(f"[WARN] rclpy.shutdown error: {e}")


if __name__ == "__main__":
    main()

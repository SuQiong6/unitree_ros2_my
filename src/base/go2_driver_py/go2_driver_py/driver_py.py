"""
    需求：该节点启动时，需要实现三个主要功能：
        1. 发布里程计消息；
        2. 广播里程计相关坐标变换；
        3. 发布关节状态消息。
    分析1：发布里程计消息
        1. 了解里程计消息字段；
        2. 数据获取的相关话题(Go2已发布相关话题)；
        3. 在功能实现上，先订阅状态话题，并转换为里程计消息，然后再发布。
    分析2：广播里程计相关坐标变换
        1. 需要发布机器人基坐标系与odom坐标系的相对关系；
        2. 坐标系相对关系可以从里程计话题中获取(Go2已发布相关话题)；
        3. 在功能实现上，先订阅相关话题，并发布。
    分析3：发布关节状态消息
        1. 了解关节状态消息；
        2. 数据获取的相关话题(Go2已发布相关话题)；
        3. 在功能实现上，先订阅低层状态话题，并转换为关节状态消息，然后再发布。
"""

import rclpy
from rclpy.node import Node
from sensor_msgs.msg import JointState
from unitree_go.msg import LowState, SportModeState
from nav_msgs.msg import Odometry
from geometry_msgs.msg import TransformStamped
from tf2_ros import TransformBroadcaster


class Driver(Node):
    def __init__(self):
        super().__init__("driver_py")
        # 声明参数
        self.declare_parameter("publish_odom_tf", True)
        self.declare_parameter("odom_frame", "odom")
        self.declare_parameter("base_frame", "base")
        # 关节状态发布器
        self.joint_state_pub_ = self.create_publisher(JointState, "joint_states", 10)
        # 低层状态订阅器
        self.low_state_sub_ = self.create_subscription(LowState, "/lf/lowstate", self.low_state_cb, 10)
        # 广播坐标变换
        self.tf_bro_ = TransformBroadcaster(self)
        # 是否发布坐标变换')
        self.publish_tf_ = self.get_parameter("publish_odom_tf").value
        # 高层状态订阅器
        self.mode_sub_ = self.create_subscription(SportModeState, "/lf/sportmodestate", self.mode_cb, 10)
        # 里程计发布器
        self.odom_pub_ = self.create_publisher(Odometry, "odom", 10)
        # 坐标系参数
        self.odom_frame_ = self.get_parameter("odom_frame").value
        self.base_frame_ = self.get_parameter("base_frame").value

    def low_state_cb(self, low_state: LowState) -> None:
        # 订阅Go2低层状态信息，组织消息并发布
        joint_state = JointState()
        # 消息头
        joint_state.header.stamp = self.get_clock().now().to_msg()
        # 各关节名称
        joint_state.name = [
            "FL_hip_joint", "FL_thigh_joint", "FL_calf_joint",
            "FR_hip_joint", "FR_thigh_joint", "FR_calf_joint",
            "RL_hip_joint", "RL_thigh_joint", "RL_calf_joint",
            "RR_hip_joint", "RR_thigh_joint", "RR_calf_joint"
        ]
        # 各关节信息转换(遍历)
        for i in range(12):
            motor = low_state.motor_state[i]  # 获取某个关节的所有信息
            joint_state.position.append(float(motor.q))  # position列表添加当前关节位置状态
            joint_state.velocity.append(float(motor.dq))  # velocity列表添加当前关节速度状态
            joint_state.effort.append(float(motor.tau_est))  # effort列表添加当前关节力矩状态
        # 关节消息发布
        self.joint_state_pub_.publish(joint_state)
        return None

    def mode_cb(self, mode: SportModeState) -> None:
        # 读取高层状态数据unitree_go/msg/SportModeState数据转换为nav_msg/msg/Odometry里程计数据并发布
        odom = Odometry()
        # 组织里程计数据
        # 消息头
        odom.header.stamp.sec = mode.stamp.sec
        odom.header.stamp.nanosec = mode.stamp.nanosec
        odom.header.frame_id = self.odom_frame_  # 里程计坐标系
        odom.child_frame_id = self.base_frame_  # 机器人基坐标系
        # 位姿
        odom.pose.pose.position.x = float(mode.position[0])
        odom.pose.pose.position.y = float(mode.position[1])
        odom.pose.pose.position.z = float(mode.position[2])
        odom.pose.pose.orientation.w = float(mode.imu_state.quaternion[0])
        odom.pose.pose.orientation.x = float(mode.imu_state.quaternion[1])
        odom.pose.pose.orientation.y = float(mode.imu_state.quaternion[2])
        odom.pose.pose.orientation.z = float(mode.imu_state.quaternion[3])
        # 速度
        odom.twist.twist.linear.x = float(mode.velocity[0])
        odom.twist.twist.linear.y = float(mode.velocity[1])
        odom.twist.twist.linear.z = float(mode.velocity[2])
        odom.twist.twist.angular.z = float(mode.yaw_speed)
        # 发布nav_msgs/msg/Odometry里程计消息
        self.odom_pub_.publish(odom)
        # 判断是否发布坐标变换
        if not self.publish_tf_:
            return None
        # 发布坐标变换
        # 组织坐标变换数据geometry_msgs/msg/TransformStamped
        transform = TransformStamped()
        transform.header.stamp = self.get_clock().now().to_msg()
        transform.header.frame_id = self.odom_frame_
        transform.child_frame_id = self.base_frame_
        # 设置两坐标系之间的偏移量
        transform.transform.translation.x = odom.pose.pose.position.x
        transform.transform.translation.y = odom.pose.pose.position.y
        transform.transform.translation.z = odom.pose.pose.position.z
        # 设置两坐标系之间的旋转变换
        transform.transform.rotation = odom.pose.pose.orientation
        # 广播坐标系变换
        self.tf_bro_.sendTransform(transform)
        return None


def main():
    # 1. 初始化ROS2客户端
    rclpy.init()
    # 2. 调用spin函数，并传入节点对象指针
    rclpy.spin(Driver())
    # 3. 资源释放
    rclpy.shutdown()
    return 0


if __name__ == '__main__':
    main()

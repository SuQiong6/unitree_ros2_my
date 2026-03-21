#!/usr/bin/env python3
import rclpy
from rclpy.node import Node

from sensor_msgs.msg import JointState, PointCloud2
from unitree_go.msg import LowState


class Go2StateAndCloudNode(Node):
    def __init__(self):
        super().__init__("go2_state_and_cloud")

        # ========= 1) /lowstate -> /joint_states =========
        self.lowstate_sub = self.create_subscription(
            LowState,
            "/lowstate",
            self.lowstate_cb,
            10
        )
        self.joint_pub = self.create_publisher(
            JointState,
            "/joint_states",
            10
        )

        # URDF一一对应的 12 个关节名
        self.joint_names = [
            "FR_hip_joint", "FR_thigh_joint", "FR_calf_joint",
            "FL_hip_joint", "FL_thigh_joint", "FL_calf_joint",
            "RR_hip_joint", "RR_thigh_joint", "RR_calf_joint",
            "RL_hip_joint", "RL_thigh_joint", "RL_calf_joint",
        ]

        # ========= 2) PointCloud2处理 =========
        # 原始点云话题
        raw_cloud_topic = "/utlidar/cloud"
        # 处理后的点云话题
        self.pub_cloud_topic = "/go2/pointcloud"

        self.cloud_sub = self.create_subscription(
            PointCloud2,
            raw_cloud_topic,
            self.cloud_cb,
            10
        )
        self.cloud_pub = self.create_publisher(
            PointCloud2,
            self.pub_cloud_topic,
            10
        )

        self.lidar_frame_id = "utlidar_lidar"

        self.get_logger().info(
            f"Go2StateAndCloudNode started. "
            f"Sub /lowstate & {raw_cloud_topic}, "
            f"pub /joint_states & {self.pub_cloud_topic}, "
            f"cloud frame -> {self.lidar_frame_id}"
        )

    # ========== 低层状态回调：发关节 ==========
    def lowstate_cb(self, msg: LowState):
        motor = msg.motor_state

        if len(motor) < 12:
            self.get_logger().warn("motor_state size < 12, skip this frame")
            return

        js = JointState()
        js.header.stamp = self.get_clock().now().to_msg()
        js.name = self.joint_names

        js.position = [
            motor[0].q, motor[1].q, motor[2].q,  # FR
            motor[3].q, motor[4].q, motor[5].q,  # FL
            motor[6].q, motor[7].q, motor[8].q,  # RR
            motor[9].q, motor[10].q, motor[11].q,  # RL
        ]

        self.joint_pub.publish(js)

    # ========== 点云回调：改frame_id并转发 ==========
    def cloud_cb(self, msg: PointCloud2):
        cloud = msg
        cloud.header.frame_id = self.lidar_frame_id
        self.cloud_pub.publish(cloud)


def main(args=None):
    rclpy.init(args=args)
    node = Go2StateAndCloudNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == "__main__":
    main()

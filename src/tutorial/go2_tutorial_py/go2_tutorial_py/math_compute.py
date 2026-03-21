import math
import transforms3d.euler as euler
from geometry_msgs.msg import Quaternion, Point


class Math_compute:
    def __init__(self):
        pass

    @staticmethod
    def get_euler_from_quat(
        x: float, y: float, z: float, w: float
    ) -> tuple[float, float, float]:
        roll, pitch, yaw = euler.quat2euler([w, x, y, z])
        return roll, pitch, yaw

    @staticmethod
    def get_quat_from_euler(roll: float, pitch: float, yaw: float) -> Quaternion:
        w, x, y, z = euler.euler2quat(roll, pitch, yaw)
        quat_msg = Quaternion()
        quat_msg.x = x
        quat_msg.y = y
        quat_msg.z = z
        quat_msg.w = w
        return quat_msg

    @staticmethod
    def normAngle(a: float) -> float:
        while a > math.pi:
            a -= 2.0 * math.pi
        while a < -math.pi:
            a += 2.0 * math.pi
        return a

    @staticmethod
    def compute_distance(start_position: Point, goal_position: Point) -> float:
        dx = goal_position.x - start_position.x
        dy = goal_position.y - start_position.y
        return math.sqrt(dx * dx + dy * dy)

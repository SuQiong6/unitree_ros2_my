"""
需求：
    编写键盘控制节点，控制Go2移动，键盘映射描述见README.md
实现流程：
    1. 引入读取键盘录入的第三方库；
    2. 编写ROS2节点；
    3. 编写按键映射逻辑。
"""

import rclpy
from rclpy.node import Node
from unitree_api.msg import Request
import termios
import sys
import tty
from typing import List, AnyStr
import threading
import json

# 定义常量字典

ROBOT_SPORT_API_IDS = {
    "DAMP": 1001,  # 阻尼控制
    "BALANCESTAND": 1002,  # 平衡站立
    "STOPMOVE": 1003,  # 停止运动
    "STANDUP": 1004,  # 站立
    "STANDDOWN": 1005,  # 站立下降
    "RECOVERYSTAND": 1006,  # 恢复站立
    "EULER": 1007,  # 欧拉角控制（姿态调整）
    "MOVE": 1008,  # 移动（线性、转向）
    "SIT": 1009,  # 坐下
    "RISESIT": 1010,  # 从坐下恢复站立
    "SWITCHGAIT": 1011,  # 切换步态
    "TRIGGER": 1012,  # 触发某事件
    "BODYHEIGHT": 1013,  # 身体高度调整
    "FOOTRAISEHEIGHT": 1014,  # 脚部抬高调整
    "SPEEDLEVEL": 1015,  # 速度级别调整
    "HELLO": 1016,  # 打招呼
    "STRETCH": 1017,  # 伸展动作
    "TRAJECTORYFOLLOW": 1018,  # 路径/轨迹跟随
    "CONTINUOUSGAIT": 1019,  # 连续步态
    "CONTENT": 1020,  # 内容模式（可能是播放多媒体）
    "WALLOW": 1021,  # 打滚 / 翻滚
    "DANCE1": 1022,  # 舞蹈1
    "DANCE2": 1023,  # 舞蹈2
    "GETBODYHEIGHT": 1024,  # 获取身体高度
    "GETFOOTRAISEHEIGHT": 1025,  # 获取脚抬高度
    "GETSPEEDLEVEL": 1026,  # 获取当前速度级别
    "SWITCHJOYSTICK": 1027,  # 切换遥操作模式 / 操纵杆模式
    "POSE": 1028,  # 姿态
    "SCRAPE": 1029,  # 刮擦动作
    "FRONTFLIP": 1030,  # 前空翻
    "FRONTJUMP": 1031,  # 前跳
    "FRONTPOUNCE": 1032,  # 前扑 / 猛扑
}


class TeleopNode(Node):
    def __init__(self):
        super().__init__("teleop_ctrl_kyboard")
        self.pub_ = self.create_publisher(Request, "/api/sport/request", 10)

    def publish(self, api_id: int, x: float = 0.0, y: float = 0.0, z: float = 0.0) -> None:
        req = Request()
        req.header.identity.api_id = api_id
        js = {"x": x, "y": y, "z": z}
        req.parameter = json.dump(js)
        self.pub_.publish(req)


def getKey(settings: List) -> AnyStr:
    # 设置读取模式(终端每读取到一个按键不需要按回车，不回显输入，也不会处理Ctrl+C等快捷键)
    tty.setraw(sys.stdin.fileno())  # fileno()返回stdin的文件描述符，
    # 获取一个按键
    key = sys.stdin.read(1)  # read(1)表示阻塞读取一个字符，知道按下任意键才返回
    # 恢复终端原始设置(如果不恢复，Ctrl+C等快捷键都将失效)
    termios.tcsetattr(sys.stdin, termios.TCSADRAIN, settings)  # termios.TCSADRAIN表示在刷新之后再恢复，避免混乱
    # 返回按键值
    return key


def main():
    # 读取键盘录入实现
    # 1. 获取标准输入流终端属性并返回
    settings = termios.tcgetattr(sys.stdin)  # 将原终端设置保存到settings

    # 2. ROS2节点实现，由于读取键盘读取是阻塞的，因此需要开辟一个线程来读取按键
    rclpy.init()
    # 子线程执行节点
    teleCtrlNode = TeleopNode()
    spinner = threading.Thread(target=rclpy.spin, args=(teleCtrlNode,))
    spinner.start()

    # 3. 循环读取按键，并映射到api_id
    # 异常处理，利用finally保证资源释放
    try:
        while True:
            key = getKey(settings)
            # if key == 'h':
            #     teleCtrlNode.publish(1016)  # 打招呼
            # 1. 结束终端判断(Ctrl+C)，退出循环并切换站立平衡状态
            if key == '\x03':
                teleCtrlNode.publish(ROBOT_SPORT_API_IDS["BALANCESTAND"])
            # 2. 运动模式切换(设置api_id)

            # 3. 运动控制(设置api_id及速度消息)

            # 4. 速度调整(设置api_id和速度消息)
    finally:
        rclpy.shutdown()
        # Go2进入站立平衡状态
        teleCtrlNode.publish(ROBOT_SPORT_API_IDS["BALANCESTAND"])


if __name__ == '__main__':
    main()

uint8[2] head
uint8 level_flag
uint8 frame_reserve
uint32[2] sn
uint32[2] version
uint16 bandwidth
MotorCmd[20] motor_cmd # 电机控制指令
	uint8 mode # 电机控制模式(FOC模式(工作模式): 0x01，stop模式(待机模式): 0x00)
	float32 q # 关节目标位置(rad)
	float32 dq # 关节目标速度(rad/s)
	float32 tau # 关节目标力矩(N)
	float32 kp # 关节刚度系数
	float32 kd # 关节阻尼系数
	uint32[3] reserve # 保留位
BmsCmd bms_cmd
	uint8 off
	uint8[3] reserve
uint8[40] wireless_remote
uint8[12] led
uint8[2] fan
uint8 gpio
uint32 reserve
uint32 crc
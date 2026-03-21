uint8[2] head # 消息头
uint8 level_flag
uint8 frame_reserve
uint32[2] sn
uint32[2] version
uint16 bandwidth
IMUState imu_state # IMU状态
	float32[4] quaternion # 四元数
	float32[3] gyroscope # 角速度(rad/s)
	float32[3] accelerometer # 加速度(m/s^s)
	float32[3] rpy # 欧拉角
	int8 temperature
MotorState[20] motor_state # 电机状态列表
	uint8 mode # 电机状态
	float32 q # 当前角度(rad)
	float32 dq # 当前角速度(rad/s)
	float32 ddq # 当前角加速度(rad/s^2)
	float32 tau_est # 估计的力矩(N·m)
	float32 q_raw # 当前角度原始数值
	float32 dq_raw # 当前角速度原始数值
	float32 ddq_raw # 当前角加速度原始数值
	int8 temperature # 温度
	uint32 lost
	uint32[2] reserve
BmsState bms_state
	uint8 version_high
	uint8 version_low
	uint8 status
	uint8 soc
	int32 current
	uint16 cycle
	int8[2] bq_ntc
	int8[2] mcu_ntc
	uint16[15] cell_vol
int16[4] foot_force
int16[4] foot_force_est
uint32 tick
uint8[40] wireless_remote
uint8 bit_flag
float32 adc_reel
int8 temperature_ntc1
int8 temperature_ntc2
float32 power_v
float32 power_a
uint16[4] fan_frequency
uint32 reserve
uint32 crc
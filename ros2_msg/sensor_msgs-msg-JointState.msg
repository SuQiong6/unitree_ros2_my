std_msgs/Header header # 消息头
	builtin_interfaces/Time stamp # 时间戳
		int32 sec # 秒
		uint32 nanosec # 纳秒
	string frame_id # 坐标系ID

string[] name # 关节名称列表
float64[] position # 各关节位置列表(rad或m)
float64[] velocity # 各关节速度列表(rad/s或m/s)
float64[] effort # 各关节力矩列表(N·m或N)
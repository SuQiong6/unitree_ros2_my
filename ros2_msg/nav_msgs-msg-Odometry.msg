std_msgs/Header header # 消息头
	builtin_interfaces/Time stamp # 时间戳
		int32 sec # 秒
		uint32 nanosec # 纳秒
	string frame_id # 对应参考坐标系(一般设置为odom坐标系，对应机器人的初始原点)

string child_frame_id # 对应机器人基坐标系(base)

geometry_msgs/PoseWithCovariance pose
	Pose pose
		Point position # 位置
			float64 x
			float64 y
			float64 z
		Quaternion orientation # 姿态(四元数)
			float64 x 0
			float64 y 0
			float64 z 0
			float64 w 1
	float64[36] covariance # 协方差矩阵

geometry_msgs/TwistWithCovariance twist # twist速度消息
	Twist twist
		Vector3  linear # 线速度
			float64 x
			float64 y
			float64 z
		Vector3  angular # 角速度
			float64 x
			float64 y
			float64 z
	float64[36] covariance # 协方差矩阵
# Go2机器人关节定义列表

Go2机器人[go2_description.urdf](../src/base/go2_description/urdf/go2_description.urdf)中定义的关节坐标系如下所示：

<p align="center">
   <img src="../readme_image/11.png" alt="Go2关节坐标系" style="width: 80%">
</p>

其中，各关节均处于零点位置，各关节编号及含义如下表所示：

<a id="go2_joint_table"></a>

|     关节     | 电机编号 |   含义    |    父坐标系    |
|:----------:|:----:|:-------:|:----------:|
|  `FL_hip`  | `0`  | 左前腿机身关节 |   `base`   |
| `FL_thigh` | `1`  | 左前腿大腿关节 |  `FL_hip`  |
| `FL_calf`  | `2`  | 左前腿小腿关节 | `FL_thigh` |
|  `FR_hip`  | `3`  | 右前腿机身关节 |   `base`   |
| `FR_thigh` | `4`  | 右前腿大腿关节 |  `FR_hip`  |
| `FR_calf`  | `5`  | 右前腿小腿关节 | `FR_calf`  |
|  `RL_hip`  | `6`  | 左后腿机身关节 |   `base`   |
| `RL_thigh` | `7`  | 左后腿大腿关节 |  `RL_hip`  |
| `RL_calf`  | `8`  | 左后腿小腿关节 | `RL_thigh` |
|  `RR_hip`  | `9`  | 右后腿机身关节 |   `base`   |
| `RR_thigh` | `10` | 右后腿大腿关节 |  `RR_hip`  |
| `RR_calf`  | `11` | 右后腿小腿关节 | `RR_thigh` |
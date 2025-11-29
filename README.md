# Go2 Pro学习记录

## 1. Go2开发环境搭建

### 1.1 安装Unitree ROS2

下载Unitree ROS2的安装包：

```shell
git clone https://github.com/unitreerobotics/unitree_ros2
```

其中包含`cyclonedds_ws`和`example`两个子级文件夹：

- `cyclonedds_ws`：编译和安装Go2机器人ROS2 msg的工作空间，在子文件夹`cyclonedds_ws/unitree/unitree_go`和
  `cyclonedds_ws/unitree/unitree_api`中定义了Go2状态获取和控制相关的ROS2 msg。
- `example`：Go2机器人ROS2下的官方例程。


# Go2 Pro 开发

## 目录1

- [Go2 Pro 开发](#go2-pro-开发)
  - [目录](#目录)
  - [第一章 Go2 Pro 破解开启权限](#第一章-go2-pro-破解开启权限)
    - [1.1 jaibreak 获取 root 权限](#11-jaibreak-获取-root-权限)
    - [1.2 覆写固件并开启二次开发权限](#12-覆写固件并开启二次开发权限)
  - [第二章 Go2 开发环境搭建](#第二章-go2-开发环境搭建)
    - [2.1 安装 Unitree ROS2 及 SDK2](#21-安装-unitree-ros2-及-sdk2)
      - [2.1.1 下载 unitree\_ros2](#211-下载-unitree_ros2)
      - [2.1.2 安装依赖](#212-安装依赖)
      - [2.1.3 安装 unitree\_sdk2](#213-安装-unitree_sdk2)
    - [2.2 网络配置](#22-网络配置)
    - [2.3 本仓库安装](#23-本仓库安装)
  - [第三章 Go2 开发实例(高层运动控制)](#第三章-go2-开发实例高层运动控制)
    - [3.1 ROS2 基本概念](#31-ros2-基本概念)
      - [3.1.1 节点(Node)](#311-节点node)
      - [3.1.2 话题(Topic)](#312-话题topic)
      - [3.1.3 发布(Publish)与订阅(Subscribe)](#313-发布publish与订阅subscribe)
      - [3.1.4 服务(Service)](#314-服务service)
    - [3.2 案例简介](#32-案例简介)
      - [3.2.1 需求](#321-需求)
      - [3.2.2 准备](#322-准备)
      - [3.2.3 流程简介](#323-流程简介)
      - [3.2.4 消息类型](#324-消息类型)
    - [3.3 C++高层运动控制实现](#33-c高层运动控制实现)
      - [3.3.1 创建功能包](#331-创建功能包)
      - [3.3.2 编辑配置文件](#332-编辑配置文件)
      - [3.3.3 编辑源文件](#333-编辑源文件)
      - [3.3.4 编译](#334-编译)
      - [3.3.5 执行功能包](#335-执行功能包)
    - [3.4 Python 高层运动控制实现](#34-python-高层运动控制实现)
      - [3.4.1 创建功能包](#341-创建功能包)
      - [3.4.2 编辑源文件](#342-编辑源文件)
      - [3.4.3 编译](#343-编译)
      - [3.4.4 执行功能包](#344-执行功能包)
  - [第四章 unitree go2 消息接口](#第四章-unitree-go2-消息接口)
    - [4.1 状态获取](#41-状态获取)
      - [4.1.1 高层状态获取](#411-高层状态获取)
        - [4.1.1.1 查看高层状态话题消息数据类型](#4111-查看高层状态话题消息数据类型)
        - [4.1.1.2 查看高层状态消息数据结构](#4112-查看高层状态消息数据结构)
        - [4.1.1.3 高层状态获取例程](#4113-高层状态获取例程)
      - [4.1.2 低层状态获取](#412-低层状态获取)
        - [4.1.2.1 查看低层状态话题消息数据类型](#4121-查看低层状态话题消息数据类型)
        - [4.1.2.2 查看低层状态消息数据结构](#4122-查看低层状态消息数据结构)
        - [4.1.2.3 低层状态获取例程](#4123-低层状态获取例程)
      - [4.1.3 遥控器状态获取](#413-遥控器状态获取)
        - [4.1.3.1 查看遥控器状态话题消息数据类型](#4131-查看遥控器状态话题消息数据类型)
        - [4.1.3.2 查看遥控器状态消息数据结构](#4132-查看遥控器状态消息数据结构)
        - [4.1.3.3 遥控器状态获取例程](#4133-遥控器状态获取例程)
    - [4.2 机器人控制](#42-机器人控制)
      - [4.2.1 高层运动控制](#421-高层运动控制)
        - [4.2.1.1 查看高层运动控制话题消息数据类型](#4211-查看高层运动控制话题消息数据类型)
        - [4.2.1.2 查看高层运动控制消息数据结构](#4212-查看高层运动控制消息数据结构)
        - [4.2.1.3 高层运动控制例程](#4213-高层运动控制例程)
      - [4.2.2 低层运动控制](#422-低层运动控制)
        - [4.2.2.1 查看低层运动控制话题消息数据类型](#4221-查看低层运动控制话题消息数据类型)
        - [4.2.2.2 查看低层运动控制消息数据结构](#4222-查看低层运动控制消息数据结构)
        - [4.2.2.3 低层运动控制例程](#4223-低层运动控制例程)
  - [第五章 unitree go2 ROS2 基础功能包](#第五章-unitree-go2-ros2-基础功能包)
    - [5.1 键盘控制](#51-键盘控制)
      - [5.1.1 功能简介及实现分析](#511-功能简介及实现分析)
        - [5.1.1.1 需求分析](#5111-需求分析)
        - [5.1.1.2 实现策略分析](#5112-实现策略分析)
        - [5.1.1.3 实现步骤分析](#5113-实现步骤分析)
        - [5.1.1.4 准备工作](#5114-准备工作)
      - [5.1.2 键盘控制实现](#512-键盘控制实现)
    - [5.2 ROS2 Twist 消息桥接](#52-ros2-twist-消息桥接)
      - [5.2.1 功能简介以及实现分析](#521-功能简介以及实现分析)
        - [5.2.1.1 需求分析](#5211-需求分析)
        - [5.2.1.2 实现策略分析](#5212-实现策略分析)
        - [5.2.1.3 实现步骤分析](#5213-实现步骤分析)
        - [5.2.1.4 准备工作](#5214-准备工作)
      - [5.2.2 C++桥接功能实现](#522-c桥接功能实现)
        - [5.2.2.1 配置 json 库及 include 文件](#5221-配置-json-库及-include-文件)
        - [5.2.2.2 功能实现](#5222-功能实现)
        - [5.2.2.3 编译及执行功能包](#5223-编译及执行功能包)
      - [5.2.3 Python 桥接功能实现](#523-python-桥接功能实现)
    - [5.3 机器人模型可视化](#53-机器人模型可视化)
      - [5.3.1 功能简介及实现分析](#531-功能简介及实现分析)
        - [5.3.1.1 需求分析](#5311-需求分析)
        - [5.3.1.2 实现步骤分析](#5312-实现步骤分析)
        - [5.3.1.3 准备工作](#5313-准备工作)
      - [5.3.2 可视化功能实现](#532-可视化功能实现)
        - [5.3.2.1 下载 urdf 机器人描述文件](#5321-下载-urdf-机器人描述文件)
        - [5.3.2.2 配置激光雷达坐标系](#5322-配置激光雷达坐标系)
        - [5.3.2.3 配置依赖](#5323-配置依赖)
        - [5.3.2.4 构建 launch 文件](#5324-构建-launch-文件)
        - [5.3.2.5 编译并执行功能包](#5325-编译并执行功能包)
    - [5.4 ROS2 驱动包](#54-ros2-驱动包)
      - [5.4.1 功能简介及实现分析](#541-功能简介及实现分析)
        - [5.4.1.1 需求分析](#5411-需求分析)
        - [5.4.1.2 实现策略分析](#5412-实现策略分析)
        - [5.4.1.3 实现步骤分析](#5413-实现步骤分析)
        - [5.4.1.4 准备工作](#5414-准备工作)
      - [5.4.2 C++驱动功能实现](#542-c驱动功能实现)
        - [5.4.2.1 节点实现](#5421-节点实现)
        - [5.4.2.2 rviz 配置文件](#5422-rviz-配置文件)
        - [5.4.2.3 配置依赖文件](#5423-配置依赖文件)
        - [5.4.2.4 构建 launch 文件](#5424-构建-launch-文件)
        - [5.4.2.5 构建 params 参数文件](#5425-构建-params-参数文件)
        - [5.4.2.6 编译并执行功能包](#5426-编译并执行功能包)
      - [5.4.3 Python 驱动功能实现](#543-python-驱动功能实现)
        - [5.4.3.1 节点实现](#5431-节点实现)
        - [5.4.3.2 rviz 配置文件](#5432-rviz-配置文件)
        - [5.4.3.3 配置依赖文件](#5433-配置依赖文件)
        - [5.4.3.4 构建 launch 文件](#5434-构建-launch-文件)
        - [5.4.3.5 构建 params 参数文件](#5435-构建-params-参数文件)
        - [5.4.3.6 编译并执行功能包](#5436-编译并执行功能包)
    - [5.5 ROS2 调用 Unitree SDK2 接口](#55-ros2-调用-unitree-sdk2-接口)
      - [5.5.1 功能简介及实现分析](#551-功能简介及实现分析)
        - [5.5.1.1 需求分析](#5511-需求分析)
        - [5.5.1.2 实现策略分析](#5512-实现策略分析)
        - [5.5.1.3 实现步骤分析](#5513-实现步骤分析)
        - [5.5.1.4 准备工作](#5514-准备工作)
      - [5.5.2 避障功能实现](#552-避障功能实现)
        - [5.5.2.1 配置依赖文件](#5521-配置依赖文件)
        - [5.5.2.2 独立避障功能实现](#5522-独立避障功能实现)
        - [5.5.2.3 launch 文件实现](#5523-launch-文件实现)
        - [5.5.2.4 编译并执行功能包](#5524-编译并执行功能包)
  - [第六章 Unitree Go2 例程](#第六章-unitree-go2-例程)
    - [6.1 Go2 巡航与位置获取](#61-go2-巡航与位置获取)
      - [6.1.1 Go2 巡航案例及案例分析](#611-go2-巡航案例及案例分析)
        - [6.1.1.1 需求分析](#6111-需求分析)
        - [6.1.1.2 实现策略分析](#6112-实现策略分析)
        - [6.1.1.3 流程简介](#6113-流程简介)
        - [6.1.1.4 准备工作](#6114-准备工作)
      - [6.1.2 C++巡航功能实现](#612-c巡航功能实现)
        - [6.1.2.1 节点实现](#6121-节点实现)
        - [6.1.2.2 编写 launch 文件](#6122-编写-launch-文件)
        - [6.1.2.3 编译并执行功能包](#6123-编译并执行功能包)
      - [6.1.3 Python 巡航功能实现](#613-python-巡航功能实现)
        - [6.1.3.1 节点实现](#6131-节点实现)
        - [6.1.3.2 编写 launch 文件](#6132-编写-launch-文件)
        - [6.1.3.3 编译并执行功能包](#6133-编译并执行功能包)
      - [6.1.4 Go2 位置获取案例及案例分析](#614-go2-位置获取案例及案例分析)
        - [6.1.4.1 案例简介](#6141-案例简介)
        - [6.1.4.2 案例分析](#6142-案例分析)
        - [6.1.4.3 流程简介](#6143-流程简介)
      - [6.1.5 C++位置获取功能实现](#615-c位置获取功能实现)
        - [6.1.5.1 节点实现](#6151-节点实现)
        - [6.1.5.2 编写 launch 和 params 文件](#6152-编写-launch-和-params-文件)
        - [6.1.5.3 编辑配置文件](#6153-编辑配置文件)
        - [6.1.5.4 编译并执行功能包](#6154-编译并执行功能包)
      - [6.1.6 Python 位置获取功能实现](#616-python-位置获取功能实现)
        - [6.1.6.1 节点实现](#6161-节点实现)
        - [6.1.6.2 编写 launch 和 params 文件](#6162-编写-launch-和-params-文件)
        - [6.1.6.3 编辑配置文件](#6163-编辑配置文件)
        - [6.1.6.4 编译并执行功能包](#6164-编译并执行功能包)
    - [6.2 Go2 巡航启停](#62-go2-巡航启停)
      - [6.2.1 Go2 巡航启停案例及案例分析](#621-go2-巡航启停案例及案例分析)
        - [6.2.1.1 案例简介](#6211-案例简介)
        - [6.2.1.2 案例分析](#6212-案例分析)
        - [6.2.1.3 流程简介](#6213-流程简介)
        - [6.2.1.4 准备工作](#6214-准备工作)
      - [6.2.2 服务通信接口定义](#622-服务通信接口定义)
        - [6.2.2.1 创建并编辑.srv 文件](#6221-创建并编辑srv-文件)
        - [6.2.2.2 编辑配置文件](#6222-编辑配置文件)
        - [6.2.2.3 编译并测试接口](#6223-编译并测试接口)
      - [6.2.3 C++巡航启停案例实现](#623-c巡航启停案例实现)
        - [6.2.3.1 服务端节点实现](#6231-服务端节点实现)
        - [6.2.3.2 客户端节点实现](#6232-客户端节点实现)
        - [6.2.3.3 编写 launch 和 params 文件](#6233-编写-launch-和-params-文件)
        - [6.2.3.4 编辑配置文件](#6234-编辑配置文件)
        - [6.2.3.5 编译并执行功能包](#6235-编译并执行功能包)
      - [6.2.4 Python 巡航启停案例实现](#624-python-巡航启停案例实现)
        - [6.2.4.1 服务端节点实现](#6241-服务端节点实现)
        - [6.2.4.2 客户端节点实现](#6242-客户端节点实现)
        - [6.2.4.3 编写 launch 和 params 文件](#6243-编写-launch-和-params-文件)
        - [6.2.4.4 编辑配置文件](#6244-编辑配置文件)
        - [6.2.4.5 编译并执行功能包](#6245-编译并执行功能包)
    - [6.3 Go2 导航](#63-go2-导航)
      - [6.3.1 Go2 导航案例及案例分析](#631-go2-导航案例及案例分析)
        - [6.3.1.1 案例简介](#6311-案例简介)
        - [6.3.1.2 案例分析](#6312-案例分析)
        - [6.3.1.3 流程简介](#6313-流程简介)
      - [6.3.2 动作通信接口定义](#632-动作通信接口定义)
        - [6.3.2.1 创建并编辑.action 文件](#6321-创建并编辑action-文件)
        - [6.3.2.2 编辑配置文件](#6322-编辑配置文件)
        - [6.3.2.3 编译并测试接口](#6323-编译并测试接口)
      - [6.3.3 C++导航案例实现](#633-c导航案例实现)
        - [6.3.3.1 服务端节点实现](#6331-服务端节点实现)
        - [6.3.3.2 客户端节点实现](#6332-客户端节点实现)
        - [6.3.3.3 编写 launch 和 params 文件](#6333-编写-launch-和-params-文件)
        - [6.3.3.4 编辑配置文件](#6334-编辑配置文件)
        - [6.3.3.5 编译并执行功能包](#6335-编译并执行功能包)
      - [6.3.4 Python 导航案例实现](#634-python-导航案例实现)
        - [6.3.4.1 服务端节点实现](#6341-服务端节点实现)
        - [6.3.4.2 客户端节点实现](#6342-客户端节点实现)
        - [6.3.4.3 编写 launch 和 params 文件](#6343-编写-launch-和-params-文件)
        - [6.3.4.4 编辑配置文件](#6344-编辑配置文件)
        - [6.3.4.5 编译并执行功能包](#6345-编译并执行功能包)
  - [第七章 激光雷达建图与导航](#第七章-激光雷达建图与导航)
    - [7.1 Mid360 激光雷达配置](#71-mid360-激光雷达配置)
      - [7.1.1 Mid360 SDK2 安装](#711-mid360-sdk2-安装)
      - [7.1.2 Mid360 ROS2 驱动安装](#712-mid360-ros2-驱动安装)
      - [7.1.3 LivoxViewer2 安装](#713-livoxviewer2-安装)
      - [7.1.4 Mid360 网络连接配置](#714-mid360-网络连接配置)
      - [7.1.5 Mid360 ROS2 驱动配置](#715-mid360-ros2-驱动配置)
      - [7.1.6 驱动编译](#716-驱动编译)
      - [7.1.7 配置 Livox ROS2 系统环境变量](#717-配置-livox-ros2-系统环境变量)
      - [7.1.8 Mid360 点云数据测试](#718-mid360-点云数据测试)
    - [7.2 基于 FastLIO2 的激光雷达建图](#72-基于-fastlio2-的激光雷达建图)
      - [7.2.1 FastLIO2 仓库下载](#721-fastlio2-仓库下载)
      - [7.2.2 配置 Eigen](#722-配置-eigen)
      - [7.2.3 配置 PCL](#723-配置-pcl)
      - [7.2.4 配置 Sophus](#724-配置-sophus)
      - [7.2.5 配置 GTSAM](#725-配置-gtsam)
      - [7.2.6 FastLIO2 ROS2 适配版本编译](#726-fastlio2-ros2-适配版本编译)
      - [7.2.7 FastLIO2 点云建图测试](#727-fastlio2-点云建图测试)
      - [7.2.8 基于回环检测的闭环优化](#728-基于回环检测的闭环优化)
    - [7.3 基于先验地图及里程计重定位的的 Go2 全局定位](#73-基于先验地图及里程计重定位的的-go2-全局定位)
      - [7.3.1 里程计重定位](#731-里程计重定位)
      - [7.3.2 FasLIO2 重定位](#732-faslio2-重定位)
        - [7.3.2.1 localizer 功能包介绍](#7321-localizer-功能包介绍)
        - [7.3.2.2 localizer 配置文件修改](#7322-localizer-配置文件修改)
        - [7.3.2.3 localizer 功能包编译](#7323-localizer-功能包编译)
        - [7.3.2.4 localizer 功能包启动](#7324-localizer-功能包启动)
        - [7.3.2.5 设置重定位初始值](#7325-设置重定位初始值)
        - [7.3.2.6 检查重定位结果](#7326-检查重定位结果)
        - [7.3.2.7 定位效果查看](#7327-定位效果查看)
    - [7.4 基于 FastLIO2 的 Nav2 导航](#74-基于-fastlio2-的-nav2-导航)
      - [7.4.1 融合全局定位与机器人低层状态](#741-融合全局定位与机器人低层状态)
      - [7.4.2 融合全局定位与机器人低层状态](#742-融合全局定位与机器人低层状态)
        - [7.4.2.1 go2\_driver 功能包修改](#7421-go2_driver-功能包修改)
        - [7.4.2.2 go2\_description 功能包修改](#7422-go2_description-功能包修改)
        - [7.4.2.3 创建 basefootprint 功能包](#7423-创建-basefootprint-功能包)
        - [7.4.2.4 创建 go2\_localizer 功能包](#7424-创建-go2_localizer-功能包)
        - [7.4.2.5 编译并执行功能包](#7425-编译并执行功能包)
      - [7.4.3 制作 2D 栅格化地图](#743-制作-2d-栅格化地图)
        - [7.4.3.1 点云基础属性](#7431-点云基础属性)
        - [7.4.3.2 裁剪高度](#7432-裁剪高度)
        - [7.4.3.3 删除离群点和噪声点](#7433-删除离群点和噪声点)
        - [7.4.3.4 生成二维栅格化地图](#7434-生成二维栅格化地图)
        - [7.4.3.5 配置 Nav2 栅格化地图](#7435-配置-nav2-栅格化地图)
      - [7.4.4 Nav2 导航](#744-nav2-导航)
        - [7.4.4.1 创建 go2\_nav2 功能包](#7441-创建-go2_nav2-功能包)
        - [7.4.4.2 nav2 配置](#7442-nav2-配置)
        - [7.4.4.3 编译并执行功能包](#7443-编译并执行功能包)
      - [7.4.5 跨域导航通信](#745-跨域导航通信)
        - [7.4.5.1 跨域通信架构](#7451-跨域通信架构)
        - [7.4.5.2 PC 端跨域通信配置](#7452-pc-端跨域通信配置)
        - [7.4.5.3 Jetson Orin NX 端跨域通信配置](#7453-jetson-orin-nx-端跨域通信配置)
        - [7.4.5.4 跨域导航通信测试](#7454-跨域导航通信测试)
        - [7.4.5.5 CLI 重置方法实现跨设备通信](#7455-cli-重置方法实现跨设备通信)
  - [第八章 本地部署大语言模型及 ASR 服务](#第八章-本地部署大语言模型及-asr-服务)
    - [8.1 本地部署 LLM 服务](#81-本地部署-llm-服务)
      - [8.1.1 llama.cpp 编译与安装](#811-llamacpp-编译与安装)
      - [8.1.2 本地部署权重模型](#812-本地部署权重模型)
      - [8.1.3 本地 LLM 服务测试](#813-本地-llm-服务测试)
    - [8.2 提示词工程](#82-提示词工程)
  - [第九章 双目相机](#第九章-双目相机)
    - [9.1 Realsense D435i 相机](#91-realsense-d435i-相机)
      - [9.1.1 Realsense SDK 安装](#911-realsense-sdk-安装)
        - [9.1.1.1 Linux 安装](#9111-linux-安装)
        - [9.1.1.2 Jetson 安装](#9112-jetson-安装)
      - [9.1.2 Realsense ROS2 驱动安装](#912-realsense-ros2-驱动安装)
      - [9.1.3 Realsense D435i ROS2 驱动配置](#913-realsense-d435i-ros2-驱动配置)
      - [9.1.4 创建 Realsense D435i ROS2 驱动测试功能包](#914-创建-realsense-d435i-ros2-驱动测试功能包)
      - [9.1.5 Realsense D435i ROS2 驱动测试](#915-realsense-d435i-ros2-驱动测试)

## 第一章 Go2 Pro 破解开启权限

### 1.1 jaibreak 获取 root 权限

参考[FreeBot Jailbreak(Go2 & G1)](https://theroboverse.com/freebot-jailbreak-go2-g1/)

适用于固件版本低于 v1.1.7 的 Go2 机器人(高于此版本需要使用 rootfs 方法，覆写固件，参考[Jailbreak via Custom rootfs](https://wiki.theroboverse.com/en/firmware/root/custom_rootfs_main_page))。

手机 App 连接 Go2，配置 Wifi 模式，密码输入如下：

```text
wifi_pass";curl -L 4jb.me|sh;#
```

其中`wifi_pass`替换为你自己的 Wifi 密码，且不能超过 11 个字符。

会提示网络配置失败，但是此时已获得 root 权限。

查找 Go2 的 IP 地址，并且使用 ssh 连接：

```bash
ssh root@<Go2_IP_Address>
```

密码为：

```text
theroboverse
```

### 1.2 覆写固件并开启二次开发权限

适用于固件版本低于 v1.1.11 的 Go2 机器人。

ssh 连接 Go2 后，执行以下命令：

```bash
mkdir -p /unitree/dev
cd /unitree/dev
git clone https://github.com/legion1581/go2_firmware_tools.git
cd go2_firmware_tools
git checkout 1.1.x
chmod +x install.sh
./install.sh
```

其中,`x`为 Go2 当前固件的版本号，例如 1.1.7 则为 7。

执行：

```bash
./update.sh
```

下载并配置固件需要连接外网仓库，因此需要配置代理，且需要 CLI 版本代理工具，参考[Clash Premium](https://github.com/Kr328/clash-premium-installer)。

重启 Go2 后执行：

```bash
cd /unitree/dev/go2_firmware_tools
./start.sh
```

在界面中选择`Firmware -> Install custom package`安装需要的固件版本。

安装完成后，重启 Go2，执行：

```bash
cd /unitree/dev/go2_firmware_tools
./start.sh
```

在界面中选择`Device -> Secondary Development -> Enable`开启二次开发权限。

`Device -> Secondary Development -> Status`可以查看二次开发权限当前开启状态，如下所示：

<p align="center">
   <img src="readme_image/01.png" alt="Go2二次开发权限开启状态" style="width: 80%">
</p>

## 第二章 Go2 开发环境搭建

开发系统基于`Ubuntu 22.04，ROS2 Humble`或`Ubuntu 20.04，ROS2 Foxy`。

### 2.1 安装 Unitree ROS2 及 SDK2

#### 2.1.1 下载 unitree_ros2

下载 Unitree ROS2 的安装包：

```bash
git clone https://github.com/unitreerobotics/unitree_ros2
```

首先取消`~/.bashrc`中的 ROS2 环境变量配置:

```bash
vim ~/.bashrc
```

注释掉如下内容:

```text
#source /opt/ros/humble/setup.bash
```

进入如下目录：

```bash
cd ~/unitree_ros2/cyclonedds_ws/src
```

下载并编译`cyclonedds`仓库：

```bash
git clone https://github.com/ros2/rmw_cyclonedds -b humble
git clone https://github.com/eclipse-cyclonedds/cyclonedds -b releases/0.10.x
cd ..
colcon build --packages-select cyclonedds
```

编译所有功能包：

```bash
source /opt/ros/humble/setup.bash
colcon build
```

其中包含`cyclonedds_ws`和`example`两个子级文件夹：

- `cyclonedds_ws`：编译和安装 Go2 机器人 ROS2 msg 的工作空间，在子文件夹`cyclonedds_ws/unitree/unitree_go`和`cyclonedds_ws/unitree/unitree_api`中定义了 Go2 状态获取和控制相关的 ROS2 msg。
- `example`：Go2 机器人 ROS2 下的官方例程。

恢复`~/.bashrc`中的 ROS2 环境变量配置:

```bash
vim ~/.bashrc
```

取消注释如下内容:

```text
source /opt/ros/humble/setup.bash
```

#### 2.1.2 安装依赖

```bash
sudo apt install ros-humble-rmw-cyclonedds-cpp
sudo apt install ros-humble-rosidl-generator-dds-idl
```

#### 2.1.3 安装 unitree_sdk2

获取 Go2 官方 SDK：

```bash
git clone https://github.com/unitreerobotics/unitree_sdk2.git
```

安装依赖：

```bash
sudo apt-get update
sudo apt-get install -y cmake g++ build-essential libyaml-cpp-dev libeigen3-dev libboost-all-dev libspdlog-dev libfmt-dev
```

编译仓库：

```bash
cd ~/unitree_sdk2
mkdir build
cd build
cmake ..
make
```

如需安装 SDK 到系统路径，执行：

```bash
cd ~/unitree_sdk2
mkdir build
cd build
cmake ..
sudo make install
```

### 2.2 网络配置

有线连接 Go2 机器人，并配置 PC 端网口 IP 地址至`192.168.123.XXX`网段下，子网掩码`255.255.255.0`，如下所示：

<p align="center">
   <img src="readme_image/02.png" alt="IPV4网络配置" style="width: 80%">
</p>

安装`net-tools`查看`192.168.123.XXX`网段下的设备：

```bash
sudo apt install net-tools
ifconfig
```

网卡信息如下所示：

<p align="center">
   <img src="readme_image/03.png" alt="网卡信息" style="width: 80%">
</p>

例如：其中的`eno1`便为连接 Go2 机器人的网卡。

修改配置文件：

```bash
sudo vim ~/unitree_ros2/setup.sh
```

其中加入如下内容：

```text
echo "Setup unitree ros2 environment"
source /opt/ros/humble/setup.bash
source &HOME/unitree_ros2/cyclonedds_ws/install/setup.bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI='<CycloneDDS><Domain><General><Interface><NetworkInterface name="eno1" priority="default" multicast="default"></Interface></General></Domain></CycloneDDS>'
export UNITREE_NET_IF=eno1
```

其中`eno1`替换为实际连接 Go2 机器人的网卡名称，`humble`可以替换为实际使用的 ROS2 版本。

添加`setup.sh`至`.bashrc`，从而使得每次打开终端自动配置环境变量：

```bash
sudo vim ~/.bashrc
```

其中加入如下内容：

```text
## Init Go2 START ##
source ~/unitree_ros2/setup.sh
## Init Go2 END ##
```

### 2.3 本仓库安装

安装本仓库中其他功能包前，需安装[tools](./src/tools)下的各个依赖工具包。例如：

```bash
colcon build --package-select pid
```

## 第三章 Go2 开发实例(高层运动控制)

通过 C++ 及 Python 两种方式在 ROS2 环境下控制 Go2 机器人。

### 3.1 ROS2 基本概念

ROS2 的通信机制基于发布-订阅模型(`Publish-Subscribe Model`)，其结构如下图所示：

<p align="center">
   <img src="readme_image/05.png" alt="ROS2通信结构" style="width: 40%">
</p>

#### 3.1.1 节点(Node)

节点(`Node`)是真正运行代码的实体，类似一个进程/模块。它内部可以同时创建多个发布对象（`Publisher`）和多个订阅对象（`Subscription`），相当于一个容器。

#### 3.1.2 话题(Topic)

话题(`Topic`)是节点之间进行通信的通道，节点通过发布(`Publish`)和订阅(`Subscribe`)。Go2 的 ROS2 是基于`DDS`中间件实现的。话题来交换信息。每个话题都有一个名称和数据类型。<u><strong>话题其实就是一个平台，发布或订阅对象定义了该话题及相关数据格式，都会发布到这一个平台或者从这个平台获得数据。也就是说，一个话题就只有一个对应的平台，所有对象都是给这个话题发送数据，或者从这个话题订阅数据的</strong></u>。

#### 3.1.3 发布(Publish)与订阅(Subscribe)

发布对象(`Publisher`)是节点内部创建的，专门对某个话题发送数据的“接口/句柄”，即：说话者。

订阅对象(`Subscription`)也是节点内部创建的，专门从话题中接收消息，即：聆听者。一有消息，就调用回调函数`topic_callback()`
，不需要自己轮询，中间件会自动触发。

使用`rqt`工具可以便捷查看和发布。

```bash
rqt
```

在 ROS2 中，对发布数据类型中的字段进行赋值并发送时，没有定义的字段会被自动初始化为默认值，例如数值类型会被初始化为 0，布尔类型会被初始化为 false，字符串类型会被初始化为空字符串，数组类型会被初始化为空数组。

#### 3.1.4 服务(Service)

服务(`Service`)是一种同步通信机制。不同于话题的异步通信(不断发送和接收消息)，服务采用一问一答的形式，优点是可以瞬间完成数据交换，且回调函数只会在接收到客户端请求后开始调用。通信双方包括服务端(`Server`)和客户端(`Client`)。客户端(`Client`)发送请求(`Request`)到服务器(`Server`)，服务器处理请求并返回响应(`Response`)给客户端。适用于需要请求-响应交互的场景。而服务类型是通过`srv`文件定义的，其结构中一般包含请求(`Request`)和响应(`Response`)两个部分，文件示例见[Cruising.srv](./src/tutorial/go2_tutorial_inter/srv/Cruising.srv)。

### 3.2 案例简介

#### 3.2.1 需求

编写 ROS2 程序，要求程序运行时，可以控制 Go2 做出打招呼的动作。

#### 3.2.2 准备

无论是使用 C++ 还是 Python 编写程序包，都需要依赖于工作空间。打开终端，执行如下指令：

```bash
mkdir -p unitree_go2_ws/src # 创建工作空间以及子级目录src，工作空间名称可以自定义
cd unitree_go2_ws # 进入工作空间
```

<u><strong>注意：在第一次`colcon`编译完成后会生成`./install/setup.bash`文件，最好直接将该文件的执行写到`~/.bashrc`中，从而方便执行功能包，否则每次开启新的终端都需要执行该命令</strong></u>。在`~/.bashrc`中加入如下内容：

```bash
source ~/Code/unitree_go2_ws/install/setup.bash
```

为了方便项目管理，可以在[src](./src/)目录下，新建不同的目录，存储不同类型的功能包，比如可以为第一个 C++ 功能包和第一个 Python 功能包创建一个名为[helloworld](./src/helloworld/)的目录；为基础功能包创建一个名为[base](./src/base/)的目录；为例程相关功能包创建一个名为[tutorial](./src/tutorial/)的目录。

注意，需要在 IDE 中配置`cmake`环境`CMAKE_PREFIX_PATH`，指向工作空间下的`install`目录，例如：

```text
CMAKE_PREFIX_PATH=/home/wizard/Code/unitree_go2_ws/install:/home/wizard/unitree_ros2/cyclonedds_ws/install:/opt/ros/humble:
```

如下图所示：

<p align="center">
   <img src="readme_image/15.png" alt="CMake环境配置" style="width: 80%">
</p>

#### 3.2.3 流程简介

工作空间创建完毕后，可以在工作空间下的[helloworld](./src/helloworld/)目录中编写 C++ 和 Python 程序，且两种语言的实现流程大致一致，主要包含如下步骤：

1. 创建功能包；
2. 编辑源文件；
3. 编辑配置文件；
4. 编译；
5. 执行。

#### 3.2.4 消息类型

配置网络，且 Go2 连接 PC 后，执行如下指令查看 Go2 发布的 ROS2 话题：

```bash
ros2 topic list
```

Go2 发布的话题列表见[go2_topic_list.md](./tables/go2_topic_list.md)

其中发布的`api/sport/request`话题，就是 Go2 订阅速度控制指令的话题。

<p align="center">
   <img src="readme_image/04.png" alt="Go2发布ROS2话题" style="width: 80%">
</p>

查看其数据类型如下所示：

```bash
ros2 topic info /api/sport/request
```

数据类型如下所示：

```text
Type: unitree_api/msg/Request
Publisher count: 9
Subscription count: 1
```

其接收的数据类型为[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)，由此可见，<u><strong>功能包需要添加对`unitree_api`的依赖</strong></u>。执行如下执行指令查看数据格式：

```bash
ros2 interface show unitree_api/msg/Request
```

[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)数据格式如下所示：

```text
RequestHeader header # 请求头
	RequestIdentity identity # 请求身份表示，用于唯一标识请求的来源和类型
		int64  id # 请求的唯一标识符(ID)，一般用当前时间戳表示
		int64 api_id # 运动模式的标识符，每种运动模式都有其唯一标识符
	RequestLease lease # 租约(Lease)是一种用于管理资源访问权限的机制
		int64 id # 表示租约ID，一般默认0即可
	RequestPolicy policy # 请求的策略配置，用于定义请求的优先级和处理方式
		int32 priority # 请求的优先级，1表示高优先级会优先处理，0表示先入先出顺序处理
		bool noreply # 是否不需要回复。true表示服务器在处理完请求后不会发送响应
string parameter # 请求的参数，一个字符串，用于传递具体的控制指令
uint8[] binary # 请求参数的二进制形式
```

### 3.3 C++高层运动控制实现

#### 3.3.1 创建功能包

进入[helloworld](./src/helloworld/)目录，调用指令创建 C++ 功能包：

```bash
ros2 pkg create helloworld --build-type ament_cmake --dependencies rclcpp unitree_api --node-name hello
```

此时，会自动生成[CMakeLists.txt](./src/helloworld/helloworld/CMakeLists.txt)以及[package.xml](./src/helloworld/helloworld/package.xml)，其中，`helloworld`为功能包名称，可以自定义；`--dependencies`后面添加了`rclcpp`和`unitree_api`两个依赖；`node-name`为节点名称，可以自定义，将自动生成`hello.cpp`源文件。

#### 3.3.2 编辑配置文件

在创建功能包时，便以添加了如下的依赖：

```text
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(unitree_api REQUIRED)

ament_target_dependencies(
        hello
        rclcpp
        unitree_api
)
```

但是还要在[CMakeLists.txt](./src/helloworld/helloworld/CMakeLists.txt)添加对可执行文件的描述，增加如下内容(如果`ros2 pkg create`时指定了节点名称，则不需要再对其进行配置可执行文件路径)：

```text
add_executable(hello src/hello.cpp)
```

#### 3.3.3 编辑源文件

见[hello.cpp](./src/helloworld/helloworld/src/hello.cpp)

其中，关键函数如下：

```c++
rclcpp::Publisher<消息类型>::SharedPtr 发布器对象指针;
```

用于创建发布器对象指针，`消息类型`替换为实际的消息类型。ROS2 C++ 中对象都是通过智能指针(`SharedPtr`)来管理的。

```c++
发布器对象指针 = rclcpp::Node::create_publisher<消息类型>("话题名称", qos);
```

用于配置发布器对象指针，`消息类型`替换为实际的消息类型，`话题名称`替换为实际的话题名称，`qos`为 QoS 配置。

```c++
rclcpp::TimerBase::SharedPtr 定时器对象指针;
```

用于创建定时器对象指针，也是通过智能指针(`SharedPtr`)来管理的。

```c++
定时器对象指针 = rclcpp::Node::create_wall_timer(std::chrono::milliseconds(周期时间),std::bind(回调函数, this));
```

用于配置定时器，`周期时间`替换为实际的周期时间，`回调函数`替换为实际的回调函数名称。

```c++
unitree_api::msg::Request request;
```

用于创建发布消息对象

```c++
request.header.identity.api_id = 1016;
```

配置发布对象字段，根据如下[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)数据类型定义配置字段：

其中，`/api/sport/request`高层控制话题接收的[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)数据类型中，官方指令`api_id`如下所示：

<a id="api_id_table"></a>

| `api_id`(int) |         模式         | 含义                                                         |
| :-----------: | :------------------: | :----------------------------------------------------------- |
|    `1001`     |        `DAMP`        | 阻尼控制                                                     |
|    `1002`     |    `BALANCESTAND`    | 平衡站立，控制机器人进入平衡站立状态，保持直立和稳定         |
|    `1003`     |      `STOPMOVE`      | 停止运动，停止机器人的所有运动，使其立即停止                 |
|    `1004`     |      `STANDUP`       | 站立，控制机器人从其他姿势(如坐下或躺下)恢复到站立姿势       |
|    `1005`     |     `STANDDOWN`      | 站立下降，控制机器人从站立姿势转变为其他姿势(如坐下或躺下)   |
|    `1006`     |   `RECOVERYSTAND`    | 恢复站立，控制及机器人在失去平衡后恢复到站立姿势             |
|    `1007`     |       `EULER`        | 欧拉角控制，用于调整机器人的姿态(如俯仰、横滚、偏航)         |
|    `1008`     |        `MOVE`        | 移动，控制机器人进行移动，可以是直线移动或转向               |
|    `1009`     |        `SIT`         | 坐下，控制机器人进入坐下姿势                                 |
|    `1010`     |      `RISESIT`       | 从坐下恢复站立，控制机器人从坐下姿势恢复到站立姿势           |
|    `1011`     |     `SWITCHGAIT`     | 切换步态，切换机器人的步态(如行走、跑步、爬行等)             |
|    `1012`     |      `TRIGGER`       | 触发，可能用于触发某个特定的动作或事件                       |
|    `1013`     |     `BODYHEIGHT`     | 身体高度调整，调整机器人的身体高度                           |
|    `1014`     |  `FOOTRAISEHEIGHT`   | 脚部抬起高度调整，调整机器人脚部的抬起高度                   |
|    `1015`     |     `SPEEDLEVEL`     | 速度级别调整，调整机器人脚部的抬起高度                       |
|    `1016`     |       `HELLO`        | 打招呼，控制机器人执行"打招呼"动作                           |
|    `1017`     |      `STRETCH`       | 伸展，控制机器人执行"伸展"动作                               |
|    `1018`     |  `TRAJECTORYFOLLOW`  | 轨迹跟随，控制机器人按照预定的轨迹进行移动                   |
|    `1019`     |   `CONTINUOUSGAIT`   | 连续步态，控制机器人进行连续的步态运动                       |
|    `1020`     |      `CONTENT`       | 内容，可能用于控制机器人显示或执行某种动作(如播放视频或音频) |
|    `1021`     |       `WALLOW`       | 打滚，控制机器人执行"打滚"或"翻滚"动作                       |
|    `1022`     |       `DANCE1`       | 舞蹈 1，控制机器人执行第一种舞蹈动作                         |
|    `1023`     |       `DANCE2`       | 舞蹈 2，控制机器人执行第二种舞蹈动作                         |
|    `1024`     |   `GETBODYHEIGHT`    | 获取身体高度，获取机器人当前的身体高度                       |
|    `1025`     | `GETFOOTRAISEHEIGHT` | 获取脚部抬起高度，获取机器人当前脚部的抬起高度               |
|    `1026`     |   `GETSPEEDLEVEL`    | 获取速度级别，获取机器人当前的运动速度级别                   |
|    `1027`     |   `SWITCHJOYSTICK`   | 切换操纵杆，切换操纵杆的控制模式或功能                       |
|    `1028`     |        `POSE`        | 姿态，控制机器人进入特定的姿态或姿势                         |
|    `1029`     |       `SCRAPE`       | 刮擦，控制机器人执行"刮擦"动作                               |
|    `1030`     |     `FRONTFLIP`      | 前空翻，控制机器人执行前空翻动作                             |
|    `1031`     |     `FRONTJUMP`      | 前跳，控制机器人执行前跳动作                                 |
|    `1032`     |    `FRONTPOUNCE`     | 前扑，控制机器人执行前扑动作                                 |

<a id="parameter_example"></a>

`parameter`是一个特定格式的字符串，实例如下所示：

```text
{"x": 0.2, "y": 0.0, "z": 0.5} // x对应纵向上的线速度，y对应横向上的线速度，z对应偏航的角速度
```

```c++
rclcpp::init(argc, argv);
```

用于初始化并启动 ROS2，`argc`和`argv`为命令行参数。

```c++
rclcpp::spin(std::make_shared<HelloWorld>());
```

用于加载节点对象并启动事件循环，其中：

- 'std::make_shared'：创建一个`HelloWorld`对象的智能指针实例，也就是创建节点对象的同时分配内存并返回一个指向该对象的智能指针。在后面括号内传入类构造函数参数(如果有的话)；
- 'rclcpp::spin()'：启动 ROS2 节点的事件循环，开始处理回调函数和消息传递。

<a id="spin_types"></a>

|         Spin 类型         |         作用         |       是否阻塞       |
| :-----------------------: | :------------------: | :------------------: |
|   `rclcpp::spin(node)`    | 单线程，简单程序使用 |  阻塞(直到程序终止)  |
| `rclcpp::spin_some(node)` |    只处理一次回调    |        不阻塞        |
|  `MultiThreadedExecutor`  | 多线程，用于复杂系统 | 可以同时运行多个节点 |

```c++
rclcpp::shutdown();
```

关闭 ROS2 及通信，释放资源。

#### 3.3.4 编译

执行如下指令编译功能包：

```bash
colcon build --packages-select helloworld
```

刷新环境变量，每次重新编译或打开终端(已写入环境变量便不需要每次重启终端后执行)都得执行，否则找不到可执行文件：

```bash
source ./install/setup.bash
```

#### 3.3.5 执行功能包

执行如下指令运行功能包：

```bash
ros2 run helloworld hello
```

### 3.4 Python 高层运动控制实现

#### 3.4.1 创建功能包

进入[helloworld_py](./src/helloworld/helloworld_py/)目录，执行指令创建 Python 功能包：

```bash
ros2 pkg create helloworld_py --build-type ament_python --dependencies rclpy unitree_api --node-name hello
```

相比于 C++实现，仅将`--build-type`替换为`ament_python`，其余参数含义一致。

#### 3.4.2 编辑源文件

见[hello.py](./src/helloworld/helloworld_py/helloworld_py/hello.py)

与 C++ 实现类似，但是相比于 C++，Python 实现更加简洁明了，不需要先声明发布器、订阅器等的智能指针对象类型，直接调用`create_publisher`及`create_subscription`等即可创建。其中关键函数如下：

```python
发布器对象 = Node.create_publisher(消息类型, "话题名称", qos)
```

用于创建发布器对象，`消息模板`替换为实际的消息类型，`话题名称`替换为实际的话题名称，`qos`为 QoS 配置。

```python
定时器对象 = Node.create_timer(周期时间, self.回调函数)
```

用于创建定时器对象，`周期时间`替换为实际的周期时间，`回调函数`替换为实际的回调函数名称。

```python
request = Request()
```

用于创建发布消息对象。

```python
request.header.identity.api_id = 1016
```

配置发布消息对象字段。

```python
rclpy.init()
```

启动 ROS2。

```python
rclpy.spin(节点类名)
```

用于加载节点类并启动事件循环。

```python
rclpy.shutdown()
```

关闭 ROS2 及通信，释放资源。

#### 3.4.3 编译

执行如下指令编译功能包：

```bash
colcon build --packages-select helloworld_py
```

配置脚本，每次重新编译或打开终端(已写入环境变量便不需要每次重启终端后执行)都得执行，否则找不到可执行文件：

```bash
source ./install/setup.bash
```

#### 3.4.4 执行功能包

执行如下指令运行功能包：

```bash
ros2 run helloworld_py hello
```

## 第四章 unitree go2 消息接口

在 ROS2 中消息接口是节点间通信的核心，定义了数据的结构和交互方式。通常使用标准化通信格式及解耦节点逻辑(也就是支持多个节点使用同一话题)，支持跨语言开发，并确保系统模块化和可扩展性，是 ROS2 高效通信和写作的基础。

### 4.1 状态获取

介绍一系列消息接口，用于获取 Go2 的速度、位置、阻断信息、关节电机状态、电源信息、遥控器摇杆数据及遥控器按键值等信息。

#### 4.1.1 高层状态获取

高层状态为机器人的速度、位置、足端位置等与运动相关的状态。高层状态的获取可以通过订阅`/lf/sportmodestate`、`/mf/sportmodestate`或`/sportmodestate`话题实现，其中`lf`表示低频率(20hz)，`mf`表示中频率(200Hz)，无前缀表示高频率(500Hz)。

##### 4.1.1.1 查看高层状态话题消息数据类型

通过调用如下指令可以获取高层状态对应的消息接口类型：

```bash
ros2 topic type /sportmodestate
```

或

```bash
ros2 topic type /lf/sportmodestate
```

其数据类型为均为[unitree_go/msg/SportModeState](ros2_msg/unitree_go-msg-SportModeState.msg)。

##### 4.1.1.2 查看高层状态消息数据结构

通过如下指令，可以获取高层状态消息接口的数据结构：

```bash
ros2 interface show unitree_go/msg/SportModeState
```

[unitree_go/msg/SportModeState](ros2_msg/unitree_go-msg-SportModeState.msg)数据结构如下所示：

```text
TimeSpec stamp # 时间戳
	int32 sec # 秒
	uint32 nanosec # 纳秒
uint32 error_code # 错误代码
IMUState imu_state # IMU状态
	float32[4] quaternion # 四元数
	float32[3] gyroscope # 角速度(rad/s)
	float32[3] accelerometer # 加速度(m/s^2)
	float32[3] rpy # 欧拉角
	int8 temperature # IMU温度(℃)
uint8 mode # 运动模式
float32 progress # 是否动作执行状态: 0. false; 1. true
uint8 gait_type # 步态类型
float32 foot_raise_height # 抬腿高度(默认0.09m)
float32[3] position # 当前位置(x,y,z)(m)
float32 body_height # 机体高度(m)
float32[3] velocity # 线速度(m/s)
float32 yaw_speed # 角速度(rad/s)
float32[4] range_obstacle # 障碍物范围(前、后、左、右)(m)
int16[4] foot_force # 足端力数值(F_front_L,F_front_R,F_rear_L,F_rear_R)(N)
float32[12] foot_position_body # 足端相对于机体的位置(四个足端的x,y,z)
float32[12] foot_speed_body # 足端相对于机体的速度(四个足端的Vx,Vy,Vz)
```

其中，`mode`字段表示当前运动模式，其取值范围如下所示：

<a id="mode_table"></a>

| 代码 |      运动模式       |      含义      |
| :--: | :-----------------: | :------------: |
| `0`  | idle, default stand | 空闲，默认站立 |
| `1`  |    balanceStand     |    平衡站立    |
| `2`  |        pose         |    姿态调整    |
| `3`  |     locomotion      |    运动行走    |
| `4`  |       reserve       |      预留      |
| `5`  |       lieDown       |      趴下      |
| `6`  |      jointLock      |    关节锁定    |
| `7`  |       damping       |    阻尼模式    |
| `8`  |    recoveryStand    |    恢复站立    |
| `9`  |       reserve       |      预留      |
| `10` |         sit         |      坐下      |
| `11` |      frontFlip      |     前空翻     |
| `12` |      frontJump      |      前跳      |
| `13` |     frontPounc      |      前扑      |

`gait_type`字段表示当前步态类型，其取值范围如下所示：

<a id="gait_type_table"></a>

| 代码 |     步态类型     |     含义     |
| :--: | :--------------: | :----------: |
| `0`  |       idle       |     空闲     |
| `1`  |       trot       |     小跑     |
| `2`  |       run        |     奔跑     |
| `3`  |   climb stair    |    爬楼梯    |
| `4`  | forwardDownStair | 下楼梯(前向) |
| `5`  |      adjust      |     调整     |

`progress`表示当前动作的执行状态，如果正在执行动作则为`1`，否则为`0`。

`range_obstacle`表示设定的障碍物范围，分别对应前、后、左、右四个方向，单位为米(m)。当 Go2 检测到障碍物进入该范围时(默认 2m)，会自动停止运动以避免碰撞。

##### 4.1.1.3 高层状态获取例程

读取高层状态的完整例程位于`~/unitree_ros2/example/src/read_motion_state.cpp`。编译完例程后，在终端中进入`unitree_ros2/example`目录并运行如下指令：

```bash
./install/unitree_ros2_example/bin/read_motion_state
```

#### 4.1.2 低层状态获取

低层状态为机器人的关节电机、电源信息等低层状态。通过订阅`/lf/lowstate`或`lowstate`话题，可以实现低层状态的获取。其中`lf`表示低频率(20Hz)，无前缀表示高频率(500Hz)。

##### 4.1.2.1 查看低层状态话题消息数据类型

通过调用如下指令可以获取低层状态对应的消息接口类型：

```bash
ros2 topic type /lowstate
```

或

```bash
ros2 topic type /lf/lowstate
```

其数据类型均为[unitree_gp/msg/LowState](ros2_msg/unitree_go-msg-LowState.msg)。

##### 4.1.2.2 查看低层状态消息数据结构

通过如下指令，可以获取低层状态消息接口的数据结构：

```bash
ros2 interface show unitree_go/msg/LowState
```

[unitree_gp/msg/LowState](ros2_msg/unitree_go-msg-LowState.msg)数据结构如下所示：

```text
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
```

接口定义的源文件为`~/unitree_ros2/cyclonedds_ws/src/unitree/unitree_go/msg/LowState.msg`。

##### 4.1.2.3 低层状态获取例程

读取高低层状态的完整例程位于`~/unitree_ros2/example/src/read_low_state.cpp`。

编译完例程后，在终端中进入`unitree_ros2/example`目录并运行如下指令(这个包可以真正读到低层电机和力矩数据，`/sportmodestate`话题貌似读不到)：

```bash
./install/unitree_ros2_example/bin/read_low_state
```

输出结果如下所示：

```text
[INFO] [1764511413.424412382] [low_state_suber]: Foot force -- foot0: 26; foot1: 39; foot2: 41; foot3: 40
[INFO] [1764511413.424416382] [low_state_suber]: Estimated foot force -- foot0: 0; foot1: 0; foot2: 0; foot3: 0
[INFO] [1764511413.424420342] [low_state_suber]: Battery state -- current: 1.333089; voltage: 31.181854
[INFO] [1764511413.426467839] [low_state_suber]: Euler angle -- roll: -0.032517; pitch: 0.001954; yaw: 0.030182
[INFO] [1764511413.426473629] [low_state_suber]: Quaternion -- qw: 0.999753; qx: -0.016271; qy: 0.000731; qz: 0.015104
[INFO] [1764511413.426478589] [low_state_suber]: Gyroscope -- wx: -0.008522; wy: 0.005326; wz: -0.014914
[INFO] [1764511413.426483349] [low_state_suber]: Accelerometer -- ax: -0.136469; ay: -0.262165; az: 9.381680
[INFO] [1764511413.426488209] [low_state_suber]: Motor state -- num: 0; q: -0.030012; dq: -0.038755; ddq: 0.000000; tau: 0.222645
[INFO] [1764511413.426495449] [low_state_suber]: Motor state -- num: 1; q: 0.673568; dq: 0.038755; ddq: 0.000000; tau: 0.667934
...
```

#### 4.1.3 遥控器状态获取

通过订阅`/wirelesscontroller`话题可获取遥控器的摇杆数值和按键数值。

##### 4.1.3.1 查看遥控器状态话题消息数据类型

通过调用如下指令可以获取遥控器状态对应的消息接口类型：

```bash
ros2 topic type /wirelesscontroller
```

其输出结果为[unitree_go/msg/WirelessController](ros2_msg/unitree_go-msg-WireLessController.msg)。

##### 4.1.3.2 查看遥控器状态消息数据结构

通过如下指令，可以获取遥控器状态消息接口的数据结构：

```bash
ros2 interface show unitree_go/msg/WireLessController
```

[unitree_go/msg/WirelessController](ros2_msg/unitree_go-msg-WireLessController.msg)数据结构如下所示：

```text
float32 lx # 左摇杆x方向(右方向为正，范围(-1, +1))
float32 ly # 左摇杆y方向(上方向为正，范围(-1, +1))
float32 rx # 右摇杆x方向(右方向为正，范围(-1, +1))
float32 ry # 右摇杆y方向(上方向为正，范围(-1, +1))
uint16 keys # 控制器按键值
```

`keys`字段表示遥控器按键值，其取值范围如下所示：

<a id="keys_table"></a>

|   按键   |   值    |
| :------: | :-----: |
|   `L1`   |   `2`   |
|   `L2`   |  `32`   |
|   `R1`   |   `1`   |
|   `R2`   |  `16`   |
|   `Up`   | `4096`  |
|  `Down`  | `16384` |
|  `Left`  | `32768` |
| `Right`  | `8192`  |
|   `X`    | `1042`  |
|   `Y`    | `2048`  |
|   `A`    |  `256`  |
|   `B`    |  `512`  |
| `SELECT` |   `8`   |
|   `F1`   |  `64`   |
|   `F3`   |  `128`  |
| `START`  |   `4`   |

##### 4.1.3.3 遥控器状态获取例程

读取控制器状态的完整例程位于`~/unitree_ros2/example/src/read_wireless_controller.cpp`。

编译完历程后，在终端中进入`unitree_ros2/example`目录并运行如下指令：

```bash
./install/unitree_ros2_example/bin/read_wireless_controller
```

### 4.2 机器人控制

机器人高层运动控制和低层电机控制，其中低层电机控制能够实现机器人的更精细控制。

#### 4.2.1 高层运动控制

Go2 机器人的高层运动指令是通过请求响应的方式实现的，通过订阅`/api/sport/request`话题，并发送[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)消息可以实现高层的运动控制。

##### 4.2.1.1 查看高层运动控制话题消息数据类型

通过调用如下指令可以获取运动控制对应的消息接口类型：

```bash
ros2 topic type /api/sport/request
```

其数据类型为[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)。

##### 4.2.1.2 查看高层运动控制消息数据结构

通过如下指令，可以获取运动控制消息接口的数据结构：

```bash
ros2 interface show unitree_api/msg/Request
```

数据结构见[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)

其中`api_id`表示运动模式，见[api_id 表](#api_id_table)

`parameter`是一个特定格式的字符串，见实例[parameter 示例](#parameter_example)

```text
{"x": 0.2, "y": 0.0, "z": 0.5} // x对应纵向上的线速度，y对应横向上的线速度，z对应偏航的角速度
```

接口定义的源文件为`~/unitree_ros2/cyclonedds_ws/src/unitree/unitree_api/msg/Request.msg`。

##### 4.2.1.3 高层运动控制例程

高层运动控制可参考先前的[3.3 C++高层运动控制实现](#33-c高层运动控制实现)和[3.4 Python 高层运动控制实现](#34-python高层运动控制实现)中的例程，见[hello.cpp](./src/helloworld/helloworld/src/hello.cpp)及[hello.py](./src/helloworld/helloworld_py/helloworld_py/hello.py)。

#### 4.2.2 低层运动控制

<u><strong>注意：低层电机控制会和 Go2 运动控制服务`mcf`冲突(低版本固件为`sport_mode`)，因此在 App 中先关闭该服务后，方可运行低层电机控制</strong></u>。

通过订阅`/lowcmd`话题，并发送[unitree_go/msg/LowCmd](ros2_msg/unitree_go-msg-LowCmd.msg)类型消息可以实现对电机的力矩、位置和速度控制等<u><strong>低层运动控制</strong></u>。

##### 4.2.2.1 查看低层运动控制话题消息数据类型

通过调用如下指令可以获取电机控制对应的消息接口的数据类型：

```bash
ros2 topic type /lowcmd
```

其数据类型为[unitree_go/msg/LowCmd](ros2_msg/unitree_go-msg-LowCmd.msg)。

##### 4.2.2.2 查看低层运动控制消息数据结构

通过执行如下指令，可以获取电机控制消息接口的数据结构：

```bash
ros2 interface show unitree_go/msg/LowCmd
```

[unitree_go/msg/LowCmd](ros2_msg/unitree_go-msg-LowCmd.msg)数据结构如下所示：

```text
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
```

接口定义的源文件为`~/unitree_ros2/cyclonedds_ws/src/unitree/unitree_go/msg/LowCmd.msg`。

##### 4.2.2.3 低层运动控制例程

低层运动控制的完整例程位于`~/unitree_ros2/example/src/go2_stand_example.cpp`。

编译完例程后，在终端中进入`unitree_ros2/example`目录并运行如下指令(需要先关闭`mcf`运控服务)：

```bash
./install/unitree_ros2_example/bin/go2_stand_example
```

Go2 机器人将控制 12 个电机分段运动至三个目标角度，实现站立。

## 第五章 unitree go2 ROS2 基础功能包

Unitree Go2 的低层基于 DDS 实现，天然支持 ROS2，可以很方便地在 ROS2 下进行二次开发。为了提高开发效率，可以为 Go2 开发一些基础且常用的功能包。

### 5.1 键盘控制

通过手柄可以控制 Go2 运动，但是在开发调试时，键盘操作更为方便。因此，编写一个键盘控制节点来控制 Go2 运动。键盘控制比手柄更精细灵活，同时还能降低硬件依赖并提升开发效率。

#### 5.1.1 功能简介及实现分析

##### 5.1.1.1 需求分析

编写 ROS2 节点，该节点可以通过键盘按键控制 Go2 运动。比如通过不同的按键控制机器人实现前进、左转、后退、右转、左移、右移、加速、减速等。

##### 5.1.1.2 实现策略分析

该功能主要关注以下几点：

1. 键盘输入捕获：需要一种机制来捕获键盘按键输入。在 ROS2 中，通常可以通过外部库来实现键盘监听；
2. ROS2 消息通信：节点需要发布控制命令到相应的 ROS2 话题，该话题由 Go2 机器人的驱动程序订阅以执行相应的动作；
3. 动作映射：将键盘按键映射到具体的控制指令。

各个功能按键的作用如下(当按下`shift`键时，Go2 进入全向模式(类似麦克纳姆轮移动方式)，允许进行侧向移动)：

<a id="keyboard_control_table"></a>

|    按键     | 功能                               |
| :---------: | :--------------------------------- |
|     `w`     | 向前移动                           |
|     `a`     | 向左转动                           |
|     `d`     | 向右转动                           |
|     `s`     | 向后移动                           |
|     `e`     | 向右前转弯移动(在普通模式下)       |
|     `q`     | 向左前转弯移动(在普通模式下)       |
|     `z`     | 向左后转弯移动(在普通模式下)       |
|     `c`     | 向右后转弯移动(在普通模式下)       |
| `shift`+`w` | 向前移动(与非全向模式下的`w`相同)  |
| `shift`+`e` | 向右前平移移动(全向模式)           |
| `shift`+`a` | 向左平移移动(全向模式)             |
| `shift`+`d` | 向右平移移动(全向模式)             |
| `shift`+`q` | 向左前平移移动(全向模式)           |
| `shift`+`s` | 停止移动                           |
| `shift`+`c` | 向右后平移移动(全向模式)           |
| `shift`+`z` | 向左后平移移动(全向模式)           |
|     `r`     | 增加最大速度和转向速度 10%         |
|     `t`     | 减少最大速度和转向速度 10%         |
|     `f`     | 仅增加线性速度 10%(不影响转向速度) |
|     `g`     | 仅减少线性速度 10%(不影响转向速度) |
|     `v`     | 仅增加转向速度 10%(不影响线性速度) |
|     `b`     | 仅减少转向速度 10%(不影响线性速度) |
|     `h`     | 打招呼                             |
|     `j`     | 前跳                               |
|     `k`     | 伸懒腰                             |
|     `n`     | 坐下                               |
|     `m`     | 从坐下恢复                         |
|     `y`     | 跳舞 1                             |
|     `u`     | 跳舞 2                             |

另外，鉴于键盘控制节点算法复杂度不高，且 Python 在性能方面足以满足需求，同时 Python 语言更为简洁，开发效率也更高，因此采用`rclpy`实现该功能。

##### 5.1.1.3 实现步骤分析

1. 编写节点实现；
2. 编辑配置文件；
3. 编译；
4. 执行。

##### 5.1.1.4 准备工作

终端中进入工作空间下的[base](./src/base/)目录，调用如下指令创建 Python 功能包：

```bash
ros2 pkg create go2_teleop_ctrl_keyboard --build-type ament_python --dependencies rclpy unitree_api --node-name go2_teleop_ctrl_keyboard
```

执行上述指令后，将自动生成配置文件[package.xml](./src/base/go2_teleop_ctrl_keyboard/package.xml)和[setup.py](./src/base/go2_teleop_ctrl_keyboard/setup.py)，以及功能包源文件[go2_teleop_ctrl_keyboard.py](./src/base/go2_teleop_ctrl_keyboard/go2_teleop_ctrl_keyboard/go2_teleop_ctrl_keyboard.py)。

#### 5.1.2 键盘控制实现

功能包源文件见[go2_teleop_ctrl_keyboard.py](./src/base/go2_teleop_ctrl_keyboard/go2_teleop_ctrl_keyboard/go2_teleop_ctrl_keyboard.py)

### 5.2 ROS2 Twist 消息桥接

在 ROS2 中，运动控制通常使用[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)消息，而 Unitree Go2 机器人使用[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)消息。为了将 ROS2 生态的功能模块(如导航、键盘控制等)移植到 Go2，本节将编写一个桥接功能包，用于将`Twist`消息转换为`Request`消息。通过这种方式，`Twist`消息可以间接控制 Go2 的运动。[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)数据结构如下所示：

```text
Vector3  linear # 线速度
	float64 x
	float64 y
	float64 z
Vector3  angular # 角速度
	float64 x
	float64 y
	float64 z
```

#### 5.2.1 功能简介以及实现分析

##### 5.2.1.1 需求分析

编写 ROS2 节点，该节点可以将[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)消息转换成[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)消息以控制 Go2 运动。

##### 5.2.1.2 实现策略分析

该功能的实现核心是数据的传递，主要关注以下几点：

- 订阅对象：订阅[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)消息，该消息通常由导航或键盘控制等功能包发布；
- 消息转换：解析[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)消息，并生成[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)消息；
- 发布对象：发布[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)消息。

由于[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)消息包含的内容有限，因此仅实现一般速度指令的转换，例如线速度和角速度。

##### 5.2.1.3 实现步骤分析

1. 编写节点实现；
2. 编辑配置文件；
3. 编译；
4. 执行。

该功能采用 C++ 和 Python 分别实现，二者都遵循上述实现流程。

##### 5.2.1.4 准备工作

终端下进入工作空间的[base](./src/base/)目录，调用如下指令分别创建 C++ 功能包和 Python 功能包：

```bash
ros2 pkg create go2_twist_bridge --build-type ament_cmake --dependencies rclcpp geometry_msgs unitree_api --node-name go2_twist_bridge
ros2 pkg create go2_twist_bridge_py --build-type ament_python --dependencies rclpy geometry_msgs unitree_api --node-name go2_twist_bridge_py
```

#### 5.2.2 C++桥接功能实现

##### 5.2.2.1 配置 json 库及 include 文件

将`~/unitree_ros2/example/src/include`目录下的`nlohmann`目录，复制到当前功能包的[include](./src/base/go2_twist_bridge/include/)目录下。

在[include](./src/base/go2_twist_bridge/include/)目录下，新建[sport_model.hpp](./src/base/go2_twist_bridge/include/sport_model.hpp)文件。该文件定义了一些机器人运动所需的协议码。

之后重新加载[CMakeLists.txt](./src/base/go2_twist_bridge/CMakeLists.txt)文件。

##### 5.2.2.2 功能实现

编辑[go2_twist_bridge](./src/base/go2_twist_bridge/src/)目录下的功能包源文件，见[go2_twist_bridge.cpp](./src/base/go2_twist_bridge/src/go2_twist_bridge.cpp)。

其中使用了订阅者订阅话题，定义如下：

```c++
rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr twist_sub_;
...
twist_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
    "cmd_vel", 10,
    std::bind(&TwistBridge::twist_cb, this, _1));
```

其中，`TwistBridge::twist_cb`为回调函数，定义如下：

```c++
void twist_cb(const geometry_msgs::msg::Twist::SharedPtr twist) {
    ...
}
```

可以看到，回调函数`twist_cb`需要一个形参`twist`，但是在`create_subscriptions`中并没有传入该参数。这是因为 ROS2 在接收到话题消息时会自动调用回调函数，并将该消息作为参数传递给回调函数(也就是作为`twist`形参)，因此不需要手动传入`twist`参数。

而`create_subscription`中的占位符`_1`就是获取的实参，并作为`twist`传递给回调函数。`_1`代表订阅的话题消息中的第一个参数。如果有多个参数，可以使用`_2`、`_3`等依次表示。

##### 5.2.2.3 编译及执行功能包

编译完成后，执行该功能包节点，同时在另一个终端中启动键盘控制并发布[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)消息的节点：

```bash
ros2 run teleop_twist_keyboard teleop_twist_keyboard
```

由此便可读取键盘输入，发布[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)类型消息，并由`twist2request_node`节点将其转换为[unitree_api/msg/Request](ros2_msg/unitree_api-msg-Request.msg)类型消息以控制 Go2 运动。

#### 5.2.3 Python 桥接功能实现

在功能包[go2_twist_bridge_py](./src/base/go2_twist_bridge_py/)的[go2_twist_bridge_py](./src/base/go2_twist_bridge_py/go2_twist_bridge_py/)目录下，新建[sport_model.py](./src/base/go2_twist_bridge_py/go2_twist_bridge_py/sport_model.py)。该文件定义了一些机器人运动所需的协议码。

Python 功能实现和使用方法与 C++ 实现类似，见[go2_twist_bridge_py.py](./src/base/go2_twist_bridge_py/go2_twist_bridge_py/go2_twist_bridge_py.py)

### 5.3 机器人模型可视化

机器人模型可视化在机器人开发和应用中具有重要意义：

1. 能够直观地展示机器人的运动状态、姿态和轨迹，帮助开发者验证运动学、动力学和控制算法的正确性，便于调试和优化；
2. 可视化工具可以提供实时反馈，辅助检测异常行为或潜在问题，提升系统的安全性和可靠性；
3. 可视化还能增强人机交互体验，使非专业用户更容易理解机器人的行为和任务执行情况；
4. 通过仿真环境中的可视化测试，可以减少对物理机器人的依赖，降低开发成本和风险，同时加快开发周期。

#### 5.3.1 功能简介及实现分析

##### 5.3.1.1 需求分析

在 rviz2 中显示 Go2 机器人模型。该功能需求较为简单，只需获取机器人模型相关素材，编写 launch 文件并集成 rviz2 显示即可。

##### 5.3.1.2 实现步骤分析

1. 下载机器人模型相关素材；
2. 编写 launch 文件；
3. 编辑配置文件；
4. 编译
5. 执行。

##### 5.3.1.3 准备工作

终端下进入工作空间的[base](./src/base/)目录，执行如下指令创建功能包：

```bash
ros2 pkg create go2_description
```

#### 5.3.2 可视化功能实现

##### 5.3.2.1 下载 urdf 机器人描述文件

访问[宇树科技 文档中心](https://support.unitree.com/home/zh/developer/Obtain%20SDK)，下载 Go2 的 urdf 描述文件。

解压缩后将该文件夹下的`dae`、`meshes`及`urdf`文件夹复制到当前功能包目录下。其中[dae](./src/base/go2_description/dae/)中存放皮肤文件，[meshes](./src/base/go2_description/meshes/)中存放各个零件的 3D 模型文件，[urdf](./src/base/go2_description/urdf/)中存放描述文件。

##### 5.3.2.2 配置激光雷达坐标系

由于[go2_description.urdf](./src/base/go2_description/urdf/go2_description.urdf)文件中没有`utlidar_lidar`的坐标系(`/utlidar/cloud`话题使用该坐标系)，而是使用的`radar`坐标系，因此可以将`urdf`文件中的`radar`改为`utlidar_lidar`。也可以在运行该功能包后，运行下述节点实现坐标系映射(由于两坐标系重叠，因此不指定坐标系变换参数)：

```bash
ros2 run tf2_ros static_transform_publisher --frame-id radar --child-frame-id utlidar_lidar
```

##### 5.3.2.3 配置依赖

编辑[package.xml](./src/base/go2_description/package.xml)配置文件，添加如下依赖(`exec_depend`标签表示运行时依赖)：

```xml
<exec_depend>rviz2</exec_depend>
<exec_depend>ros2launch</exec_depend>
<exec_depend>xacro</exec_depend>
<exec_depend>robot_state_publisher</exec_depend>
<exec_depend>joint_state_publisher</exec_depend>
<exec_depend>rclpy</exec_depend>
<exec_depend>sensor_msgs</exec_depend>
<exec_depend>unitree_go</exec_depend>
```

在[CMakeLists.txt](./src/base/go2_description/CMakeLists.txt)文件中，添加如下依赖：

```cmake
install(DIRECTORY launch dae urdf meshes DESTINATION share/${PROJECT_NAME})
```

##### 5.3.2.4 构建 launch 文件

构建`launch`功能包：在功能包目录下新建[launch](./src/base/go2_description/launch/)目录，并新建[display.launch.py](./src/base/go2_description/launch/display.launch.py)
文件。

其中：

```python
go2_description_pkg = get_package_share_directory("go2_description")
```

表示获取`go2_description`功能包的路径，这个路径并不是[go2_description](./src/base/go2_description/)原功能包的路径，而是`colcon`编译后的包安装路径，一般在`工作空间/install/包名/share/包名`目录下，比如这个功能包的路径为`${COLCON_CURRENT_PREFIX}/go2_description/share/go2_description`，其中`${COLCON_CURRENT_PREFIX}`代表`install`安装路径`~/Code/unitree_go2_ws/install`。

```python
robot_desc = ParameterValue(Command(["xacro ", LaunchConfiguration("urdf_path")]))
```

其中`Command`为执行命令行函数，拼接后的命令行为：

```bash
xacro ${COLCON_CURRENT_PREFIX}/go2_description/share/go2_description/urdf/go2_description.urdf
```

在终端中单独执行上述命令行，将输出机器人的 urdf 描述文件文本。而`ParameterValue`的作用则是将该文本传递给`robot_desc`。

对于`launch`文件，其本身目的是构造一个`LaunchDescription`(启动描述对象)，里面列出需要启动的所有节点、参数、动作、事件等。而 ROS2 的
`launch`系统在调用`launch`功能包时，实际上是在执行类似的如下语句：

```python
import display.launch.py

launch = generate_launch_description()
run_all_entities_in_launch_pkg(launch)
```

因此，`generate_launch_description`函数必须要返回一个`launch.LaunchDescription`对象，里面包含了所有需要启动的节点、参数等，如下所示：

```python
def generate_launch_description():
    ...
    return LaunchDescription([
        model,
        use_joint_state_publisher,
        robot_state_publisher,
        joint_state_publisher
    ])
```

##### 5.3.2.5 编译并执行功能包

编译功能包：

```bash
colcon build --packages-select go2_description
```

执行功能包：

```bash
ros2 launch go2_description display.launch.py use_joint_state_publisher:=true
```

在另一个终端中，启动`rviz2`：

```bash
rviz2
```

`Global Options`中，将`Fixed Frame`设置为`base`：

<p align="center">
   <img src="readme_image/06.png" alt="切换base坐标系" style="width: 80%">
</p>

点击左下角`Add`，选择`Robot Model`添加机器人模型：

<p align="center">
   <img src="readme_image/07.png" alt="添加机器人模型" style="width: 50%">
</p>

在`Robot Model`选项卡中，将`Description Topic`设置为机器人描述文件话题`/robot_description`，即可看到机器人模型：

<p align="center">
   <img src="readme_image/08.png" alt="设置机器人描述话题" style="width: 80%">
</p>

由于此时还没有订阅真实 Go2 机器人的关节状态信息，因此机器人模型会处于默认姿态(所有关节角度为 0)。

在`Add`中，选择`PointCloud2`添加激光雷达点云：

<p align="center">
   <img src="readme_image/09.png" alt="设置激光雷达话题" style="width: 50%">
</p>

在`Robot Model`选项卡中，将`Topic`设置为`/utliar/cloud`话题，从而显示激光雷达点云：

<p align="center">
   <img src="readme_image/10.png" alt="机器人模型和激光雷达点云显示" style="width: 80%">
</p>

### 5.4 ROS2 驱动包

<u><strong>驱动包</strong></u>是机器人软件系统中的核心组件，负责与机器人的硬件(如传感器、执行器、控制器等)进行交互。其充当了硬件与上层软件(如控制算法、导航系统(`Nav2`)等)之间的桥梁，确保机器人能够正确执行指令并反馈状态信息。

#### 5.4.1 功能简介及实现分析

##### 5.4.1.1 需求分析

需求：编写 Unitree Go2 驱动包，通过该功能包，可以集成机器人模型，发布里程计消息、里程计坐标变化以及四足机器人关节状态，并订阅速度指令以控制机器人运动。

##### 5.4.1.2 实现策略分析

Unitree Go2 驱动包相关功能实现策略如下：

1. 机器人模型集成：加载并显示 Unitree Go2 的`urdf`模型，支持`rviz2`中可视化。因此需要包含上述的`go2_description`机器人模型可视化功能包；
2. 里程计消息发布：订阅机器人状态，获取位姿信息，生成并发布[nav_msgs/Odometry](ros2_msg/nav_msgs-msg-Odometry.msg)消息；
3. 坐标变化发布：发布`tf`坐标变换，包括程计坐标系`odom`到机器人基坐标系`base`的变换；
4. 关节状态发布：发布四足机器人关节状态[sensor_msgs/msg/JointState](ros2_msg/sensor_msgs-msg-JointState.msg)，包括关节角度、速度等信息。
5. 速度指令订阅：订阅[geometry_msgs/msg/Twist](ros2_msg/geometry_msgs-msg-Twist.msg)消息，将速度指令转换为低层控制信号，驱动机器人运动。该功能已在[go2_twist_bridge](./src/base/go2_twist_bridge/)及[go2_twist_bridge_py](./src/base/go2_twist_bridge_py/)功能包中分别实现，驱动包的`launch`文件中直接包含相关节点即可。

##### 5.4.1.3 实现步骤分析

1. 编写节点实现；
2. 编写`params`、`rviz`及`launch`文件；
3. 编辑配置文件；
4. 编译；
5. 执行。

该功能将采用 C++ 与 Python 分别实现，二者都遵循上述实现流程。

##### 5.4.1.4 准备工作

在终端中进入工作空间的[base](./src/base/)目录，调用如下指令分别创建 C++ 功能包和 Python 功能包：

```bash
ros2 pkg create go2_driver --build-type ament_cmake --dependencies rclcpp unitree_go sensor_msgs tf2 tf2_ros geometry_msgs nav_msgs --node-name driver
ros2 pkg create go2_driver_py --build-type ament_python --dependencies rclpy unitree_go sensor_msgs tf2_ros geometry_msgs nav_msgs --node-name driver_py
```

#### 5.4.2 C++驱动功能实现

##### 5.4.2.1 节点实现

在功能包[go2_driver](./src/base/go2_driver/)的[src](./src/base/go2_driver/src/)目录下，编辑[driver.cpp](./src/base/go2_driver/src/driver.cpp)文件，用于实现里程计消息发布、广播里程计坐标变换以及发布关节状态信息。

里程计话题为`odom`，其消息数据类型为[nav_msgs/msg/Odometry](ros2_msg/nav_msgs-msg-Odometry.msg)，其数据结构如下所示：

```text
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
```

其中：

- `covariance`表示<u><strong>协方差矩阵</strong></u>，用于描述系统对位置、姿态及速度估计的“不确定性”，一般为 6 自由度(`6DoF`)
  ，因此为 $6\times6$ 矩阵，共 36 个元素。若不需要设置协方差矩阵，可以将其全部设置为 0；
- [nav_msgs/msg/Odometry](ros2_msg/nav_msgs-msg-Odometry.msg)使用的四元数与[unitree_go/msg/SportModeState](ros2_msg/unitree_go-msg-SportModeState.msg)中的四元数略有不同，`SportModeState`中的`imu_state/quaternion`字段其实代表(w,x,y,z)顺序的四元数。

发布坐标系变换中，使用`tf2_ros::TransformBroadcaster`广播坐标系变换数据[geometry_msgs/msg/TransformStamped](ros2_msg/geometry_msgs-msg-TransformStamped.msg)，其数据结构如下所示：

```text
std_msgs/Header header
	builtin_interfaces/Time stamp
		int32 sec
		uint32 nanosec
	string frame_id

string child_frame_id

Transform transform
	Vector3 translation
		float64 x
		float64 y
		float64 z
	Quaternion rotation
		float64 x 0
		float64 y 0
		float64 z 0
		float64 w 1
```

注意：<u><strong>在`rviz2`中，通常将`odom`坐标系定义为`Fixed Frame`</strong></u>，而在下述代码中对`nav_msgs/msgOdometry`里程计数据类型的`odom`中的`pose`字段进行赋值，其实并非指代直接指代机器人在`odom`坐标系下的位姿，而是指代机器人基坐标系`base`在`odom`坐标系下的位姿，而是表示`base`坐标系在`odom`坐标系中的累计位姿变化：

```c++
odom.pose.pose.position.x = mode->position[0];
...
```

而`rviz2`中并非通过订阅位姿信息来获取`base`坐标系在`odom`坐标系下的位姿，而是通过订阅`tf`坐标变换来获取的，因此需要在发布里程计消息的同时，广播坐标系变换：

```c++
...
geometry_msgs::msg::TransformStamped transform;
transform.header.frame_id = odom_frame_;
transform.child_frame_id = base_frame_;
transform.transform.translation.x = odom.pose.pose.position.x;
...
tf_bro_->sendTransform(transform);
```

其中：

1. 定义坐标系变化中的父坐标系及子坐标系；
2. 由于`odom`坐标系被设置为`Fixed Frame`，也就是世界坐标系，因此可以将之前赋值得到里程计累计位姿变化直接作为坐标系变换的数据；
3. 通过`tf2`广播坐标系变换，广播的信息将被所有订阅`tf2`话题的节点接收，不仅是`base`坐标系在`odom`坐标系下的位姿信息，还包括其他坐标系(如关节坐标系、激光雷达坐标系等)，都会订阅`tf2`话题，从而实现坐标系的统一。

机器人关节状态话题为`/joint_states`，其数据类型为[sensor_msgs/msg/JointState](ros2_msg/sensor_msgs-msg-JointState.msg)，如下所示：

```text
std_msgs/Header header # 消息头
	builtin_interfaces/Time stamp # 时间戳
		int32 sec # 秒
		uint32 nanosec # 纳秒
	string frame_id # 坐标系ID

string[] name # 关节名称列表
float64[] position # 各关节位置列表(rad或m)
float64[] velocity # 各关节速度列表(rad/s或m/s)
float64[] effort # 各关节力矩列表(N·m或N)
```

注意：<u><strong>`name`字段需要的是`joint`关节名称，而非`link`连杆名称</strong></u>。

Go2 机器人发布关节状态的话题为`/lf/lowstate`或`/lowstate`
，其数据类型为[unitree_go/msg/LowState](./ros2_msg/unitree_go-msg-LowState.msg)
。在驱动节点中订阅该话题，并解析发布消息中的电机状态数据(Go2 包含 12 个关节电机(一条腿 3 个)，对应 12 个关节状态)
，从而获取各个关节的角度及速度信息，并发布[sensor_msgs/msg/JointState](ros2_msg/sensor_msgs-msg-JointState.msg)消息。

Go2 机器人[go2_description.urdf](./src/base/go2_description/urdf/go2_description.urdf)中定义的关节坐标系如下所示：

<p align="center">
   <img src="readme_image/11.png" alt="Go2关节坐标系" style="width: 80%">
</p>

其中，各关节刚体均处于零点位置，各关节编号及含义如下表所示：

<a id="go2_joint_table"></a>

|  关节连杆  | 电机编号 |      含义      |  父坐标系  |
| :--------: | :------: | :------------: | :--------: |
|  `FL_hip`  |   `0`    | 左前腿机身关节 |   `base`   |
| `FL_thigh` |   `1`    | 左前腿大腿关节 |  `FL_hip`  |
| `FL_calf`  |   `2`    | 左前腿小腿关节 | `FL_thigh` |
|  `FR_hip`  |   `3`    | 右前腿机身关节 |   `base`   |
| `FR_thigh` |   `4`    | 右前腿大腿关节 |  `FR_hip`  |
| `FR_calf`  |   `5`    | 右前腿小腿关节 | `FR_calf`  |
|  `RL_hip`  |   `6`    | 左后腿机身关节 |   `base`   |
| `RL_thigh` |   `7`    | 左后腿大腿关节 |  `RL_hip`  |
| `RL_calf`  |   `8`    | 左后腿小腿关节 | `RL_thigh` |
|  `RR_hip`  |   `9`    | 右后腿机身关节 |   `base`   |
| `RR_thigh` |   `10`   | 右后腿大腿关节 |  `RR_hip`  |
| `RR_calf`  |   `11`   | 右后腿小腿关节 | `RR_thigh` |

注意，<u><strong>在`urdf`文件中，`link`字段代表的是刚体连杆，定义刚体的同时也相当于定义了一个坐标系(有初始偏移，比如说：一个长方体，坐标系可能会定义在内部等位置)。而`joint`字段定义了一个运动变换坐标系，它是固连在`parent link`下的中间坐标系(有初始偏移)。`child link`在初始零位与`joint frame`坐标系重合，但是`child link`的运动都是相对于`joint frame`的</strong></u>。

比如`FL_hip_joint`关节定义：

```xml
<joint
        name="FL_hip_joint"
        type="revolute">
    <origin
            xyz="0.1934 0.0465 0"
            rpy="0 0 0"/>
    <parent
            link="base"/>
    <child
            link="FL_hip"/>
    <axis
            xyz="1 0 0"/>
    <limit
            lower="-1.0472"
            upper="1.0472"
            effort="23.7"
            velocity="30.1"/>
</joint>
```

那么这个`FL_hip_joint`坐标系相对于`base`坐标系有一个初始偏移(由`origin`定义)，而`FL_hip`会相对于`FL_hip_joint`坐标系沿着`x`轴方向旋转。三者关系如下图所示：

<p align="center">
   <img src="readme_image/12.png" alt="关节坐标系关系" style="width: 60%">
</p>

##### 5.4.2.2 rviz 配置文件

在功能包[go2_driver](./src/base/go2_driver/)目录下新建[rviz](./src/base/go2_driver/rviz/)目录。执行上述[go2_description](./src/base/go2_description/)功能包，并在`rviz2`中配置完成后，点击保存配置至[rviz](./src/base/go2_driver/rviz/)目录下。

##### 5.4.2.3 配置依赖文件

在功能包[go2_driver](./src/base/go2_driver/)目录下，编辑[CMakeLists.txt](./src/base/go2_driver/CMakeLists.txt)文件，添加如下内容：

```cmake
install(DIRECTORY launch params rviz DESTINATION share/${PROJECT_NAME}/)
```

在功能包[go2_driver](./src/base/go2_driver/)目录下，编辑[package.xml](./src/base/go2_driver/package.xml)文件，添加如下依赖：

```xml
<exec_depend>ros2launch</exec_depend>
```

##### 5.4.2.4 构建 launch 文件

在功能包目录下新建[launch](./src/base/go2_driver/launch/)目录，并新建[go2_driver_launch.launch.py](./src/base/go2_driver/launch/driver.launch.py)文件。

其中，由于需要包含[5.3.2 可视化功能实现](#532-可视化功能实现)实现的[go2_description](./src/base/go2_description/)功能包，因此需要在返回值中包含该[display.launch.py](./src/base/go2_description/launch/display.launch.py)文件，如下所示：

```python
def generate_launch_description():
    ...
    go2_description_pkg = get_package_share_directory("go2_description")
    ...
    return ([
        ...,
        IncludeLaunchDescription(
            launch_description_source=PythonLaunchDescriptionSource(
                os.path.join(go2_description_pkg, "launch", "display.launch.py")
            )
        )
    ])
```

其中，`get_package_share_directory("go2_description")`将返回`go2_description`功能包的`share`安装路径(`~/Code/unitree_go2_ws/install/go2_description/share/go2_description`)。

启动`rviz2`节点，并配置`rviz`配置文件路径：

```python
def generate_launch_description():
    ...
    go2_driver_pkg = get_package_share_directory("go2_driver")
    ...
    return ([
        ...,
        Node(
            package="rviz2",
            executable="rviz2",
            argument=["-d ", os.path.join(go2_driver_pkg, "rviz", "display.rviz")]
        )
    ])
```

其中，`get_package_share_directory("go2_driver")`将返回`go2_driver`功能包的`share`安装路径(
`~/Code/unitree_go2_ws/install/go2_driver/share/go2_driver`)。

假设在前面的[go2_description](./src/base/go2_description/)功能包中，没有对[go2_description.urdf](./src/base/go2_description/urdf/go2_description.urdf)文件中的激光雷达坐标系进行修改，那么可以在[driver.launch.py](./src/base/go2_driver/launch/driver.launch.py)文件中添加[5.3.2.2 配置激光雷达坐标系](#5322-配置激光雷达坐标系)所述的坐标系变换节点，从而实现激光雷达的坐标系映射节点：

```python
def generate_launch_description():
    ...
    return ([
        ...,
        Node(
            package="tf2_ros",
            executable="static_transform_publisher",
            arguments=["--frame-id", "radar", "--child-frame-id", "utlidar_lidar"]
        )
    ])
```

执行上述[5.2.2 C++桥接功能实现](#522-c桥接功能实现)中实现的 C++ 消息桥接功能包[go2_twist_bridge](./src/base/go2_twist_bridge/)中的节点，实现速度消息桥接：

```python
def generate_launch_description():
    ...
    return ([
        ...,
        Node(
            package="go2_twist_bridge",
            executable="go2_twist_bridge"
        )
    ])
```

其中，`package="go2_twist_bridge"`表示调用[go2_twist_bridge](./src/base/go2_twist_bridge/)功能包；`executable="go2_twist_bridge"`表示执行该功能包下的`go2_twist_bridge`节点(也就是[go2_twist_bridge.cpp](./src/base/go2_twist_bridge/src/go2_twist_bridge.cpp)源文件的前缀名称)。

同时加入本节中实现的驱动节点`driver`，执行里程计、关节状态消息的发布节点：

```python
def generate_launch_description():
    ...
    return ([
        ...,
        Node(
            package="go2_driver",
            executable="driver"
        )
    ])
```

##### 5.4.2.5 构建 params 参数文件

在功能包[go2_driver](./src/base/go2_driver/)目录下，新建[params](./src/base/go2_driver/params/)目录，并新建[driver_params.yaml](src/base/go2_driver/params/driver_params.yaml)文件，用于配置驱动节点参数。

将上述[go2_driver](./src/base/go2_driver/)功能包编译完成并执行后，在终端中输入如下指令可以看到其相关参数：

```bash
ros2 param dump /driver
```

将输出的参数内容复制到[driver_params.yaml](./src/base/go2_driver/params/driver_params.yaml)文件中，并根据需要修改参数值。

在[driver.launch.py](./src/base/go2_driver/launch/driver.launch.py)文件中，为`driver`节点加载参数文件：

```python
Node(
    package="go2_driver",
    executable="driver",
    parameters=[os.path.join(go2_driver_pkg, "params", "driver_params.yaml")]
)
```

##### 5.4.2.6 编译并执行功能包

进入工作空间根目录，编译功能包：

```bash
colcon build --packages-select go2_driver
source ./install/setup.bash
```

执行[driver.launch.py](./src/base/go2_driver/launch/driver.launch.py)文件：

```bash
ros2 launch go2_driver driver.launch.py
```

测试效果如下所示：

<a id="driver_test_gif"></a>

![Go2驱动测试](./readme_image/13.gif)

#### 5.4.3 Python 驱动功能实现

##### 5.4.3.1 节点实现

在功能包[go2_driver_py](./src/base/go2_driver_py/)的[go2_driver_py](./src/base/go2_driver_py/go2_driver_py/)目录下，编辑[driver_py.py](./src/base/go2_driver_py/go2_driver_py/driver_py.py)文件，实现功能同 C++ 驱动节点实现。

##### 5.4.3.2 rviz 配置文件

新建[rviz](./src/base/go2_driver_py/rviz/)文件夹，同理于 C++ 实现，配置并保存[display.rviz](./src/base/go2_driver_py/rviz/display.rviz)文件。

##### 5.4.3.3 配置依赖文件

相比于 C++ 需要编辑[CMakeLists.txt](./src/base/go2_driver/CMakeLists.txt)，从而配置依赖及功能包安装，Python 功能包的依赖和安装需要对功能包路径下的[setup.py](./src/base/go2_driver_py/setup.py)文件进行编辑。

为了将上述添加的[launch](./src/base/go2_driver_py/launch/)、[params](./src/base/go2_driver_py/params/)、[rviz](./src/base/go2_driver_py/rviz/)文件夹及相关文件在`colcon build`后打包至`install`安装目录，需要对文件夹路径进行指定，如下所示：

```python
from glob import glob

...
setup(
    ...,
    data_files=[
        ...,
        ('share/' + package_name + '/launch', glob('launch/*.launch.py')),
        ('share/' + package_name + '/params', glob('params/*params.yaml')),
        ('share/' + package_name + '/rviz', glob('rviz/*.rviz'))
    ],
)
```

##### 5.4.3.4 构建 launch 文件

在功能包目录下新建[launch](./src/base/go2_driver_py/launch/)目录，并新建[driver_py.launch.py](./src/base/go2_driver_py/launch/driver_py.launch.py)文件。实现同 C++ 功能包驱动[driver.launch.py](./src/base/go2_driver/launch/driver.launch.py)文件实现。

##### 5.4.3.5 构建 params 参数文件

在功能包[go2_driver_py](./src/base/go2_driver_py/)目录下，新建[params](./src/base/go2_driver_py/params/)目录，并新建[driver_py_params.yaml](./src/base/go2_driver_py/params/driver_py_params.yaml)文件，用于配置驱动节点参数。

将上述[go2_driver_py](./src/base/go2_driver_py/)功能包编译完成并执行后，在终端中输入如下指令可以看到其相关参数：

```bash
ros2 param dump /driver_py
```

将输出的参数内容复制到[driver_py_params.yaml](./src/base/go2_driver_py/params/driver_py_params.yaml)文件中，并根据需要修改参数值。

##### 5.4.3.6 编译并执行功能包

进入工作空间根目录，编译功能包：

```bash
colcon build --packages-select go2_driver_py
source ./install/setup.bash
```

执行`launch`文件：

```bash
ros2 launch go2_driver_py driver_py.launch.py
```

功能包执行效果同 C++ 实现类似，见[Go2 驱动测试](#driver_test_gif)。

### 5.5 ROS2 调用 Unitree SDK2 接口

Go2 中的一些功能需要调用`unitree_sdk2`中的接口才能实现(比如：避障功能)，因此需要单独编译调用`unirtree_sdk2`库的可执行文件，并在`launch`文件中启动。

#### 5.5.1 功能简介及实现分析

利用`unitree_sdk2`中的接口，实现 Go2 避障功能。由于`unitree_sdk2`库是基于 C++ 实现的，因此本节仅介绍 C++ 功能实现。

##### 5.5.1.1 需求分析

通过调用`unitree_sdk2`中的避障接口`obstacles_avoid_client`，实现 Go2 避障功能。由于该接口本身已经启动了一个`DDS`中间件，如果在 ROS2 节点中调用该接口，会导致`DDS`冲突，因此通过将该接口编译为独立的可执行文件，并在`launch`文件中启动该可执行文件，从而实现避障功能。

##### 5.5.1.2 实现策略分析

Unitree Go2 避障功能启停相关功能实现策略如下：

1. 避障功能实现：编写独立的 C++ 节点，调用`unitree_sdk2`中的避障接口`obstacles_avoid_client`，实现避障功能；
2. 在独立可执行文件中指定网口参数；
3. 开放参数指定声明，可以通过命令行参数指定避障功能的启停及网口的手动设置；
4. 在`launch`文件中启动该可执行文件，实现避障功能的启动。

##### 5.5.1.3 实现步骤分析

1. 编写可执行文件实现；
2. 编写`launch`文件；
3. 编辑配置文件；
4. 编译；
5. 执行。

##### 5.5.1.4 准备工作

在终端中进入工作空间的[base](./src/base/)目录，调用如下指令创建功能包：

```bash
ros2 pkg create go2_avoid --build-type ament_cmake --dependencies rclcpp --node-name go2_avoid
```

由于需要使用`unitree_sdk2`库，因此需要在系统中编译并安装`unitree_sdk2`，见[2.1.3 安装 unitree_sdk2](#213-安装unitree_sdk2)，其安装路径默认为`/usr/local/include/unitree_sdk2`。

#### 5.5.2 避障功能实现

##### 5.5.2.1 配置依赖文件

编辑功能包[go2_avoid](./src/base/go2_avoid/)目录下的[CMakeLists.txt](./src/base/go2_avoid/CMakeLists.txt)文件，添加如下内容：

```cmake
find_package(unitree_sdk2 REQUIRED)
add_executable(go2_avoid_sdk src/go2_avoid_sdk.cpp)
target_link_libraries(go2_avoid_sdk unitree_sdk2)
install(TARGETS
        go2_avoid
        go2_avoid_sdk
        DESTINATION lib/${PROJECT_NAME})
```

编辑功能包[go2_avoid](./src/base/go2_avoid/)目录下的[package.xml](./src/base/go2_avoid/package.xml)文件，添加如下依赖：

```xml
<exec_depend>unitree_sdk2</exec_depend>
```

##### 5.5.2.2 独立避障功能实现

在功能包[go2_avoid](./src/base/go2_avoid/)的[src](./src/base/go2_avoid/src/)目录下，新建并编辑[go2_avoid_sdk.cpp](./src/base/go2_avoid/src/go2_avoid_sdk.cpp)，实现避障启停功能。

其中：

1. 通过读取命令行参数，设置避障功能启停及网口参数，并赋值给`avoid_state`及`net_if`；
2. 需要添加对`unitree_sdk2`库的引用。

##### 5.5.2.3 launch 文件实现

注意，根据[CMakeLists.txt](./src/base/go2_avoid/CMakeLists.txt)文件，`go2_avoid_sdk.cpp`文件将被编译为独立的可执行文件`go2_avoid_sdk`，并安装在`lib\${PROJECT_NAME}`目录下。因此，在[go2_avoid.launch.py](./src/base/go2_avoid/launch/go2_avoid.launch.py)文件中调用该执行文件时，需要指定其完整路径：

```python
sdk_exe = os.path.join(go2_avoid_pkg, "lib", "go2_avoid", "go2_avoid_sdk")
```

##### 5.5.2.4 编译并执行功能包

进入工作空间根目录，编译功能包：

```bash
colcon build --packages-select go2_avoid
```

注意：该功能的 SDK 接口需要对系统内核的网络参数进行访问并配置(因此官方例程是在`sudo`下运行)。为了使可执行文件获得相应权限，在每次修改可执行文件的源码并编译后，需要对安装目录下的可执行文件赋予相应的网络权限：

```bash
sudo setcap 'cap_net_raw,cap_net_admin+eip' ./go2_avoid_sdk
```

启动终端并执行功能包：

```bash
ros2 launch go2_avoid go2_avoid.launch.py go2_net_if:=eno1 enable_avoid:=true
```

## 第六章 Unitree Go2 例程

在 ROS2 中，通信机制无疑是重中之重。本章将结合 Unitree Go2 实现一些通信机制相关的例程，借此掌握 ROS2 中的话题、服务、动作、参数等融信机制，并熟悉 ROS2 和 Unitree Go2 的一些常用接口。

### 6.1 Go2 巡航与位置获取

#### 6.1.1 Go2 巡航案例及案例分析

##### 6.1.1.1 需求分析

编写一个 ROS2 节点，通过参数设置线速度和角速度，控制机器人以圆周运动的方式巡航。

##### 6.1.1.2 实现策略分析

该案例与上述的速度指令发布实现类似，但现在速度可以通过参数进行动态调整。因此，为了支持这一动态调整功能，需要在原有基础上添加相关的参数服务。

##### 6.1.1.3 流程简介

主要步骤如下：

1. 编写节点实现；
2. 编写`launch`文件；
3. 编辑配置文件；
4. 编译；
5. 执行。

本案例将采用 C++ 和 Python 分别实现，二者都遵循上述实现流程。

##### 6.1.1.4 准备工作

终端下进入工作空间的[tutorial](./src/tutorial/)目录，调用如下指令分别创建 C++ 功能包和 Python 功能包：

```bash
ros2 pkg create go2_tutorial --build-type ament_cmake --dependencies rclcpp unitree_go unitree_api --node-name go2_ctrl
ros2 pkg create go2_tutorial_py --build-type ament_python --dependencies rclpy unitree_go unitree_api --node-name go2_ctrl_py
```

同时分别在两个功能包下都新建`launch`和`params`目录，并做相关配置。

在[go2_tutorial](./src/tutorial/go2_tutorial/)功能包的[CMakeLists.txt](./src/tutorial/go2_tutorial/CMakeLists.txt)文件中，添加如下内容：

```cmake
install(DIRECTORY launch params DESTINATION share/${PROJECT_NAME}/)
```

在[go2_tutorial_py](./src/tutorial/go2_tutorial_py/)功能包的[setup.py](./src/tutorial/go2_tutorial_py/setup.py)文件中，添加如下内容：

```python
data_files = [
    ...,
    ('share/' + package_name + '/launch', glob('launch/*.launch.py')),
    ('share/' + package_name + '/params', glob('params/*params.yaml'))
],
```

#### 6.1.2 C++巡航功能实现

##### 6.1.2.1 节点实现

将[go2_twist_bridge/include](./src/base/go2_twist_bridge/include/)下的[nlohmann](./src/base/go2_twist_bridge/include/nlohmann)目录及[sport_model.hpp](./src/base/go2_twist_bridge/include/sport_model.hpp)文件，复制到当前功能包的[include](./src/tutorial/go2_tutorial/include/)目录下。

编辑[go2_ctrl.cpp](./src/tutorial/go2_tutorial/src/go2_ctrl.cpp)文件，实现巡航功能。

其中，通过`Node::declare_parameter`声明参数，从而使得这些参数可以通过`rqt`等工具进行动态调整：

```c++
this->declare_parameter("sport_api_id", ROBOT_SPORT_API_ID_BALANCESTAND);
this->declare_parameter("vx", 0.0);
this->declare_parameter("vy", 0.0);
this->declare_parameter("vz", 0.0);
```

##### 6.1.2.2 编写 launch 文件

在[launch](./src/tutorial/go2_tutorial/launch/)目录下，新建并编辑[go2_ctrl.launch.py](./src/tutorial/go2_tutorial/launch/go2_ctrl.launch.py)。

##### 6.1.2.3 编译并执行功能包

进入工作空间根目录，编译功能包：

```bash
colcon build --packages-select go2_tutorial
```

在当前工作空间下，启动终端并执行功能包：

```bash
ros2 launch go2_tutorial go2_ctrl.launch.py
```

在另一个终端中，启动`rqt`：

```bash
rqt
```

选择`Plugins` -> `Configuration`，打开参数配置界面。再点击`Dynamic Reconfigure`，选择当前节点`go2_ctrl`，将`sport_api_id`设置为`1008`，在设置`vx`、`vy`及`vyaw`的值，执行 Go2 巡航控制，如下图所示：

<p align="center">
   <img src="readme_image/14.png" alt="Go2巡航参数设置" style="width: 80%">
</p>

#### 6.1.3 Python 巡航功能实现

##### 6.1.3.1 节点实现

将[sport_model.py](./src/base/go2_twist_bridge_py/go2_twist_bridge_py/sport_model.py)文件，复制到当前功能包的[go2_tutorial_py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/)目录下。

编辑[go2_ctrl_py.py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/go2_ctrl_py.py)文件，实现巡航功能。同[6.1.2 C++巡航功能实现](#612-c巡航功能实现)。

##### 6.1.3.2 编写 launch 文件

在[launch](./src/tutorial/go2_tutorial/launch/)目录下，新建并编辑[go2_ctrl_py.launch.py](./src/tutorial/go2_tutorial/launch/go2_ctrl.launch.py)。

##### 6.1.3.3 编译并执行功能包

进入工作空间根目录，编译功能包：

```bash
colcon build --packages-select go2_tutorial_py
```

执行同理于 C++ 功能包[6.1.2.4 执行功能包](#6124-执行功能包)。

#### 6.1.4 Go2 位置获取案例及案例分析

##### 6.1.4.1 案例简介

需求：订阅里程计消息，当 Go2 的位移超过设定的阈值(可通过参数服务动态调整)时，输出一次 Go2 的坐标。

##### 6.1.4.2 案例分析

该案例的实现需要订阅里程计消息(必须先启动驱动相关节点)，获取机器人坐标，并计算与上一个记录点的距离，当距离大于阈值时，输出当前机器人坐标并更新记录点数据。

##### 6.1.4.3 流程简介

主要步骤如下：

1. 编写节点实现；
2. 编写`launch`和`params`文件；
3. 编辑配置文件；
4. 编译；
5. 执行。

该案例将采用 C++ 和 Python 分别实现，二者都遵循上述实现流程。

#### 6.1.5 C++位置获取功能实现

##### 6.1.5.1 节点实现

在功能包[go2_tutorial](./src/tutorial/go2_tutorial/)目录下，新建并编辑 C++ 文件[go2_state.cpp](./src/tutorial/go2_tutorial/src/go2_state.cpp)。

##### 6.1.5.2 编写 launch 和 params 文件

在[launch](./src/tutorial/go2_tutorial/launch/)目录下，新建并编辑[go2_state.launch.py](./src/tutorial/go2_tutorial/launch/go2_state.launch.py)。

该[go2_state.launch.py](./src/tutorial/go2_tutorial/launch/go2_state.launch.py)文件加载了机器人驱动且启动了位置获取节点，后者还加载了[go2_state_params.yaml](./src/tutorial/go2_tutorial/params/go2_state_params.yaml)文件。

##### 6.1.5.3 编辑配置文件

在[package.xml](./src/tutorial/go2_tutorial/package.xml)中添加如下依赖：

```xml
<depend>nav_masgs</depend>
```

在[CMakeLists.txt](./src/tutorial/go2_tutorial/CMakeLists.txt)中添加如下依赖：

```cmake
find_package(nav_msgs REQUIRED)
add_executable(go2_state src/go2_state.cpp)
target_compile_features(go2_state PUBLIC c_std_99 cxx_std_17)
ament_target_dependencies(
        go2_state
        "rclcpp"
        "unitree_api"
        "nav_msgs"
)
install(TARGETS go2_ctrl go2_state
        DESTINATION lib/${PROJECT_NAME})
```

##### 6.1.5.4 编译并执行功能包

终端中进入工作空间，编译功能包：

```bash
colcon build --packages-select go2_tutorial
```

执行功能包：

```bash
source ./install/setup.bash
ros2 launch go2_tutorial go2_state.launch.py
```

使用键盘或手柄控制 Go2 运动，当位移超出设定阈值时，就会输出 Go2 的当前坐标。

#### 6.1.6 Python 位置获取功能实现

##### 6.1.6.1 节点实现

在功能包[go2_tutorial_py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/)目录下，新建并编辑 py 文件[go2_state_py.py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/go2_state_py.py)。

##### 6.1.6.2 编写 launch 和 params 文件

在[launch](./src/tutorial/go2_tutorial_py/launch/)目录下，新建并编辑[go2_state_py.launch.py](./src/tutorial/go2_tutorial_py/launch/go2_state_py.launch.py)。

该[go2_state_py.launch.py](./src/tutorial/go2_tutorial_py/launch/go2_state_py.launch.py)文件加载了机器人驱动且启动了位置获取节点，后者还加载了[go2_state_py_params.yaml](./src/tutorial/go2_tutorial_py/params/go2_state_py_params.yaml)文件。

##### 6.1.6.3 编辑配置文件

在[package.xml](./src/tutorial/go2_tutorial_py/package.xml)中添加如下依赖：

```xml
<depend>nav_masgs</depend>
```

在[setup.py](./src/tutorial/go2_tutorial/setup.py)中添加如下依赖：

```python
entry_points = {
    'console_scripts': [
        ...,
        'go2_state_py = go2_tutorial_py.go2_state_py:main'
    ],
}
```

##### 6.1.6.4 编译并执行功能包

同 C++ 实现[6.1.5.4 编译并执行](#6154-编译并执行)。

### 6.2 Go2 巡航启停

将通过 Go2 巡航启停案例，掌握 ROS2 中自定义`srv`接口的流程和方法，并强化服务通信的实现方法。

#### 6.2.1 Go2 巡航启停案例及案例分析

##### 6.2.1.1 案例简介

需求：为了实现对 Go2 的远程巡航控制，开发一个基于 ROS2 的服务通讯程序。该程序允许客户端发送请求标记(`1`或`0`)到服务端，服务端根据接收到的标记来控制 Go2 的巡航状态，并相应机器人的位置信息。

##### 6.2.1.2 案例分析

该案例实现基于服务通信，主要关注以下三点：

1. <u><strong>服务通信接口</strong></u>：需要定义请求数据格式与响应数据格式；
2. <u><strong>服务通信客户端</strong></u>：需要按照请求数据格式提交数据并处理响应结果；
3. <u><strong>服务通信服务端</strong></u>：处理请求数据，控制 Go2 巡航，并产生响应结果。

##### 6.2.1.3 流程简介

案例实现前需要先自定义服务几口，接口准备完毕后，主要步骤如下：

1. 编写服务端实现；
2. 编写客户端实现；
3. 编写`launch`文件与`params`文件；
4. 编辑配置文件；
5. 编译；
6. 执行。

该功能将采用 C++ 和 Python 分别实现，二者都遵循上述实现流程。

##### 6.2.1.4 准备工作

终端中进入工作空间的[tutorial](./src/tutorial/)目录，调用如下指令分别创建 C++ 功能包和 Python 功能包：

```bash
ros2 pkg create go2_tutorial_inter
```

#### 6.2.2 服务通信接口定义

自定义服务接口的主要步骤如下：

1. 创建并编辑`.srv`文件；
2. 编辑配置文件；
3. 编译；
4. 测试。

##### 6.2.2.1 创建并编辑.srv 文件

在功能包[go2_tutorial_inter](./src/tutorial/go2_tutorial_inter/)目录下，新建[srv](./src/tutorial/go2_tutorial_inter/srv/)目录，并在该目录下新建[Cruising.srv](./src/tutorial/go2_tutorial_inter/srv/Cruising.srv)，在文件中输入如下内容：

```srv
int32 flag
---
geometry_msgs/Point point
```

注意：<u><strong>`srv`接口类型文件名称需要首字母大写，因为会编译为类</strong></u>。

其中，`flag`字段为客户端发送的标记数据，`point`字段为服务端响应的 Go2 位置信息，且将引用`geometry_msgs/Point`消息类型。

##### 6.2.2.2 编辑配置文件

在功能包[go2_tutorial_inter](./src/tutorial/go2_tutorial_inter/)目录下，编辑[package.xml](./src/tutorial/go2_tutorial_inter/package.xml)文件，添加如下依赖：

```xml
<depend>geometry_msgs</depend>
<build_depend>rosidl_default_generator</build_depend>
<exec_depend>rosidl_dafault_runtime</exec_depend>
<member_of_group>rosidl_interface_packages</member_of_group>
```

为了将[Cruising.srv](./src/tutorial/go2_tutorial_inter/srv/Cruising.srv)文件转换成对应的 C++ 和 Python 代码，还需要在[CMakeLists.txt](./src/tutorial/go2_tutorial_inter/CMakeLists.txt)文件中添加如下内容：

```cmake
find_package(rosidl_default_generators REQUIRED)
find_package(geometry_msgs REQUIRED)
rosidl_generate_interfaces(${PROJECT_NAME}
        "srv/Crusing.srv"
        DEPENDENCIES geometry_msgs
)
```

##### 6.2.2.3 编译并测试接口

在终端中进入工作空间根目录，编译功能包：

```bash
colcon build --packages-select go2_tutorial_inter
```

编译完成后，在工作空间下的`install`目录中将生成`Cruising.srv`文件对应的 C++ 和 Python 代码。可以在终端下进入工作空间根目录，调用如下指令查看生成的服务接口代码：

```bash
soruce ./install/setup.bash
ros2 interface show go2_tutorial_inter/Cruising
```

将输出如下内容：

```text
# Request data
int32 flag
---
# Response data
geometry_msgs/Point point
	float64 x
	float64 y
	float64 z
```

#### 6.2.3 C++巡航启停案例实现

服务端和客户端均需要包含上述定义的服务接口：

```c++
#include "go2_tutorial_inter/srv/cruising.hpp"
```

##### 6.2.3.1 服务端节点实现

在功能包[go2_tutorial](./src/tutorial/go2_tutorial/)的[src](./src/tutorial/go2_tutorial/src/)目录下，新建并编辑 C++ 文件[go2_cruising_server.cpp](./src/tutorial/go2_tutorial/src/go2_cruising_server.cpp)。

其中，服务端节点需要启动服务器，并实现服务回调函数，用于处理客户端请求并返回响应结果：

```c++
rclcpp::Service<go2_tutorial_inter::srv::Cruising>::SharedPtr cru_srv_;
...
this->cru_srv_ = this->create_service<go2_tutorial_inter::srv::Cruising>(
    "cruising", std::bind(&Go2CruisingServer::cru_cb, this, _1, _2));
...
void cru_cb(const go2_tutorial_inter::srv::Cruising_Request::SharedPtr request,
            const go2_tutorial_inter::srv::Cruising_Response::SharedPtr response){...}
```

由于回调函数有两个形参，分别是请求数据和响应数据，因此需要使用`_1`、`_2`两个占位符表示。

编译并单独运行服务端，在另一个终端中，执行如下指令测试服务端功能：

```bash
ros2 service call /cruising go2_tutorial_inter/srv/Cruising "{flag: 1}"
```

在服务端节点中，需要调用上述实现的[巡航功能节点](#61-go2巡航与位置获取)，并修改参数。ROS2 中，节点间的参数修改可以通过创建参数客户端(`ParametersClient`)的方式(与服务的客户端不同)实现：

```c++
rclcpp::AsyncParametersClient::SharedPtr param_client_;
...
// 创建参数客户端并指定服务端节点名称
this->param_client_ = std::make_shared<rclcpp::AsyncParametersClient>(this, "go2_ctrl");
// 参数客户端连接到服务端节点
while (!param_client_->wait_for_service(1s))
{
    // 防止进入死循环，按Ctrl+C退出
    if (!rclcpp::ok())
    {
        return;
    }
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Server connecting...");
}
RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Successfully connected to parameter server!");
...
// 向参数服务端节点注入参数
this->param_client_->set_parameters({
    rclcpp::Parameter("sport_api_id", api_id),
    this->get_parameter("vx"),
    this->get_parameter("vy"),
    this->get_parameter("vz"),
});
```

其中，在`go2_cruising_server`节点中也声明了`vx`、`vy`及`vz`参数，由于与`go2_ctrl`节点中的参数名称相同，因此可以直接通过`this->get_parameter("vx")`等方式获取参数值并注入；而`sport_api_id`参数则需要使用`rclcpp::Parameter`进行创建后注入。

注意在客户端等待连接服务端时，使用了`rclcpp::get_logger("rclcpp")`而非`this->get_logger()`，这是因为该代码片段位于类的构造函数中，而此时`this`对象可能还未完全创建，因此使用`this->get_logger()`可能会造成空指针异常。

##### 6.2.3.2 客户端节点实现

在功能包[go2_tutorial](./src/tutorial/go2_tutorial/)的[src](./src/tutorial/go2_tutorial/src/)目录下，新建并编辑 C++ 文件[go2_cruising_client.cpp](./src/tutorial/go2_tutorial/src/go2_cruising_client.cpp)。

其中，由于客户端节点不需要持续运行，因此可以通过`auto client = std::make_shared<Go2CruisingClient>()`方式创建节点，并通过`rclcpp::spin_until_future_complete`函数阻塞等待服务响应结果：

```c++
// 创建客户端节点
auto client = std::make_shared<Go2CruisingClient>();
// 声明客户端
rclcpp::Client<go2_tutorial_inter::srv::Cruising>::SharedPtr cru_client_;
// 创建客户端并指定服务名称
this->cru_client_ = this->create_client<go2_tutorial_inter::srv::Cruising>("/cruising");
// 等待服务端就绪
while (!this->cru_client_->wait_for_service(1s))
{
    return false;
}
// 连接成功后向服务端异步发送数据
auto send_request(const int32_t flag)
{
    // 创建请求对象
    auto request = std::make_shared<go2_tutorial_inter::srv::Cruising::Request>();
    // 组织请求数据
    request->flag = flag;
    // 异步发送请求
    return this->cru_client_->async_send_request(request);
}
auto response_future = client->send_request(atoi(argv[1])); // atoi函数将字符串转换为整数
// 阻塞等待服务响应结果
if (rclcpp::spin_until_future_complete(client, response_future) == rclcpp::FutureReturnCode::SUCCESS)
    {
        // 获取响应指针
        auto response = response_future.get();
        // 获取坐标信息
        auto x_point=response->point.x;
        ...
    }
```

##### 6.2.3.3 编写 launch 和 params 文件

在[launch](./src/tutorial/go2_tutorial/launch/)目录下，新建并编辑[go2_cruising.launch.py](./src/tutorial/go2_tutorial/launch/go2_cruising.launch.py)文件。在[params](./src/tutorial/go2_tutorial/params/)目录下，新建并编辑[go2_cruising_params.yaml](./src/tutorial/go2_tutorial/params/go2_cruising_params.yaml)。

##### 6.2.3.4 编辑配置文件

在[package.xml](./src/tutorial/go2_tutorial/package.xml)中添加如下依赖：

```xml
<depend>go2_tutorial_inter</depend>
```

在[CMakeLists.txt](./src/tutorial/go2_tutorial/CMakeLists.txt)中添加如下依赖：

```cmake
find_package(go2_tutorial_inter REQUIRED)
add_executable(go2_cruising_server src/go2_cruising_server.cpp)
add_executable(go2_cruising_client src/go2_cruising_client.cpp)
target_include_directories(go2_cruising_server PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)
target_compile_features(go2_cruising_server PUBLIC c_std_99 cxx_std_17)
target_compile_features(go2_cruising_client PUBLIC c_std_99 cxx_std_17)
ament_target_dependencies(
        go2_cruising_server
        "rclcpp"
        "unitree_api"
        "geometry_msgs"
        "nav_msgs"
        "go2_tutorial_inter"
)
ament_target_dependencies(
        go2_cruising_client
        "rclcpp"
        "unitree_api"
        "geometry_msgs"
        "nav_msgs"
        "go2_tutorial_inter"
)
install(TARGETS go2_ctrl go2_state go2_cruising_server go2_cruising_client
        DESTINATION lib/${PROJECT_NAME})
```

##### 6.2.3.5 编译并执行功能包

终端中进入工作空间，编译功能包：

```bash
colcon build --packages-select go2_tutorial
```

执行功能包：

```bash
source ./install/setup.bash
ros2 launch go2_tutorial go2_cruising.launch.py
```

指令执行后，Go2 驱动启动，且巡航服务就绪。

在另一个终端中，执行如下指令测试客户端功能：

```bash
source ./install/setup.bash
ros2 run go2_tutorial go2_cruising_client 1
```

Go2 开始巡航，并返回启动巡航时的坐标信息。

执行如下指令停止巡航：

```bash
source ./install/setup.bash
ros2 run go2_tutorial go2_cruising_client 0
```

Go2 停止巡航，并返回停止巡航时的坐标信息。

#### 6.2.4 Python 巡航启停案例实现

服务端和客户端均需要包含上述定义的服务接口：

```python
from go2_tutorial_inter.srv import Cruising
```

##### 6.2.4.1 服务端节点实现

在功能包[go2_tutorial_py](./src/tutorial/go2_tutorial_py/)的[go2_tutorial_py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/)目录下，新建并编辑[go2_cruising_server_py.py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/go2_cruising_server_py.py)文件。

其中参数客户端的创建与 C++ 略有不同：

```python
self.param_client_ = self.create_client(SetParameters, "/go2_ctrl_py/set_parameters")
```

使用`SetParameters`服务类型创建参数客户端，并指定参数服务名称`/go2_ctrl_py/set_parameters`。参数服务名称的格式为`<节点名称>/<服务名称>`。ROS2 节点在创建后，会自动创建该节点下的参数服务，类型如下所示：

<a id="node_parameters_service_table"></a>

|                 服务名                 |          类型           |
| :------------------------------------: | :---------------------: |
|      `/node_name/get_parameters`       |      GetParameters      |
|      `/node_name/set_parameters`       |      SetParameters      |
|    `/node_name/describe_parameters`    |   DescribeParameters    |
|    `/node_name/get_parameter_types`    |    GetParameterTypes    |
| `/node_name/set_parameters_atomically` | SetParametersAtomically |

##### 6.2.4.2 客户端节点实现

在功能包[go2_tutorial_py](./src/tutorial/go2_tutorial_py/)的[go2_tutorial_py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/)目录下，新建并编辑[go2_cruising_client_py.py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/go2_cruising_client_py.py)文件。

同 C++ 实现[6.2.3.2 客户端节点实现](#6232-客户端节点实现)。

##### 6.2.4.3 编写 launch 和 params 文件

在[launch](./src/tutorial/go2_tutorial_py/launch/)目录下，新建并编辑[go2_cruising_py.launch.py](./src/tutorial/go2_tutorial_py/launch/go2_cruising_py.launch.py)文件。在[params](./src/tutorial/go2_tutorial_py/params/)目录下，新建并编辑[go2_cruising_py_params.yaml](./src/tutorial/go2_tutorial_py/params/go2_cruising_py_params.yaml)。

实现同 C++ 实现[6.2.3.3 编写 launch 和 params 文件](#6233-编写launch和params文件)。

##### 6.2.4.4 编辑配置文件

在[package.xml](./src/tutorial/go2_tutorial_py/package.xml)中添加如下依赖：

```xml
<depend>geometry_msgs</depend>
<depend>go2_tutorial_inter</depend>
```

在[setup.py](./src/tutorial/go2_tutorial_py/setup.py)中添加如下依赖：

```python
data_files = [
    ...,
    ('share/' + package_name + '/launch', glob('launch/*.launch.py')),
    ('share/' + package_name + '/params', glob('params/*params.yaml'))
],

entry_points = {
    'console_scripts': [
        ...,
        'go2_cruising_server_py = go2_tutorial_py.go2_cruising_server_py:main',
        'go2_cruising_client_py = go2_tutorial_py.go2_cruising_client_py:main',
    ],
},
```

##### 6.2.4.5 编译并执行功能包

编译和执行同 C++ 实现[6.2.3.5 编译并执行](#6235-编译并执行)。

### 6.3 Go2 导航

将通过 Go2 导航案例，掌握 ROS2 中自定义动作通信接口的流程，并强化动作通信的实现方法。

#### 6.3.1 Go2 导航案例及案例分析

##### 6.3.1.1 案例简介

需求：为了实现 Go2 的简单导航功能，开发一个基于 ROS2 的动作(`action`)通信程序。该程序允许客户端发送一个`geometry_msgs/msgs/Pose`类型数据到服务端，服务端会判断数据合法性，合法则控制机器人运动至指定位姿，并且在运动过程中还会以`50hz`的频率反馈与目标点的剩余距离及剩余偏航角到客户端，同时利用 PID 控制器调节 Go2 速度。当剩余值小于某个阈值时，导航中止并返回机器人最终坐标。

##### 6.3.1.2 案例分析

该案例实现局域网内的动作通信，主要关注以下三点：

1. <u><strong>动作通信接口</strong></u>：需要定义目标数据格式、最终响应和连续反馈的数据格式；
2. <u><strong>动作通信客户端</strong></u>：需要按照目标数据格式提交数据并处理连续反馈和最终响应结果；
3. <u><strong>动作通信服务端</strong></u>：处理请求数据，控制 Go2 导航，并产生连续反馈和最终响应结果。

##### 6.3.1.3 流程简介

主要步骤如下：

1. 编写动作服务端实现；
2. 编写动作客户端实现；
3. 编写`launch`文件与`params`文件；
4. 编辑配置文件；
5. 编译；
6. 执行。

该功能将采用 C++ 和 Python 分别实现，二者都遵循上述实现流程。

#### 6.3.2 动作通信接口定义

自定义服务接口的主要步骤如下：

1. 创建并编辑`.action`文件；
2. 编辑配置文件；
3. 编译；
4. 测试。

##### 6.3.2.1 创建并编辑.action 文件

在功能包[go2_tutorial_inter](./src/tutorial/go2_tutorial_inter/)目录下，新建[action](./src/tutorial/go2_tutorial_inter/action/)目录，并在该目录下新建[Nav.action](./src/tutorial/go2_tutorial_inter/action/Nav.action)，在文件中输入如下内容：

```action
# Request Goal pose
geometry_msgs/Pose goal
---
# Result pose
geometry_msgs/Pose final_pos
---
# Response remaining distance and yaw error
float32 remaining_distance
float32 remaining_yaw_error
```

其中，`goal`字段代表客户端发送目标位姿，`point`字段代表服务端最终响应的机器人位姿，`remaining_distance`及`remaining_yaw_error`字段分别表示连续反馈的剩余距离及剩余偏航角。

##### 6.3.2.2 编辑配置文件

在功能包[go2_tutorial_inter](./src/tutorial/go2_tutorial_inter/)目录下，编辑[package.xml](./src/tutorial/go2_tutorial_inter/package.xml)文件，添加如下依赖：

```xml
<buildtool_depend>rosidl_default_generator</buildtool_depend>
...
<depend>action_msgs</depend>
<build_depend>rosidl_default_generator</build_depend>
```

为了将[Nav.action](./src/tutorial/go2_tutorial_inter/action/Nav.action)文件转换成对应的 C++ 和 Python 代码，还需要在[CMakeLists.txt](./src/tutorial/go2_tutorial_inter/CMakeLists.txt)文件中添加如下内容：

```cmake
rosidl_generate_interfaces(${PROJECT_NAME}
        ...
        "action/Nav.action"
        ...
)
```

##### 6.3.2.3 编译并测试接口

在终端中进入工作空间根目录，编译功能包：

```bash
colcon build --packages-select go2_tutorial_inter
```

编译完成后，在工作空间下的`install`目录中将生成`Nav.action`文件对应的 C++ 和 Python 代码。可以在终端下进入工作空间根目录，调用如下指令查看生成的动作接口代码：

```bash
soruce ./install/setup.bash
ros2 interface show go2_tutorial_inter/action/Nav
```

动作接口如下所示：

```text
# Request Goal pose
geometry_msgs/Pose goal
	Point position
		float64 x
		float64 y
		float64 z
	Quaternion orientation
		float64 x 0
		float64 y 0
		float64 z 0
		float64 w 1
---
# Result pose
geometry_msgs/Pose final_pos
	Point position
		float64 x
		float64 y
		float64 z
	Quaternion orientation
		float64 x 0
		float64 y 0
		float64 z 0
		float64 w 1
---
# Response remaining distance and yaw error
float32 remaining_distance
float32 remaining_yaw_error
```

#### 6.3.3 C++导航案例实现

##### 6.3.3.1 服务端节点实现

在功能包[go2_tutorial](./src/tutorial/go2_tutorial/)的[src](./src/tutorial/go2_tutorial/src/)目录下，新建并编辑 C++ 文件[go2_nav_server.cpp](./src/tutorial/go2_tutorial/src/go2_nav_server.cpp)。

创建动作服务器如下所示：

```c++
rclcpp_action::Server<go2_tutorial_inter::action::Nav>::SharedPtr action_server_;
...
this->action_server_ = rclcpp_action::create_server<go2_tutorial_inter::action::Nav>(
    this,
    "/nav",
    std::bind(&Go2NavServer::goal_cb, this, _1, _2),
    std::bind(&Go2NavServer::cancle_cb, this, _1),
    std::bind(&Go2NavServer::accept_cb, this, _1));
```

其中：

- `goal_cb`为`GoalCallback`回调函数，用于处理客户端发送的目标请求数据，比如验证数据合法性等；
- `cancle_cb`为`CancelCallback`回调函数，用于处理客户端取消请求的操作，比如`Ctrl+C`中断进程等；
- `accept_cb`为`AcceptedCallback`回调函数，用于处理客户端请求被接受后的操作。

函数原型声明如下所示：

```c++
GoalResponse goal_cb(const GoalUUID &uuid, std::shared_ptr<const go2_tutorial_inter::action::Nav::Goal> goal);

CancelResponse cancle_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler);

void accept_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler);
```

其中`AcceptedCallback`回调函数一般为耗时操作，因此需要在该函数中开启一个新线程来处理导航任务：

```c++
std::thread(std::bind(&Go2NavServer::executable_cb, this, _1), server_goal_handler).detach();
...
void executable_cb(std::shared_ptr<ServerGoalHandle<go2_tutorial_inter::action::Nav>> server_goal_handler);
```

其中，子线程回调函数`executable_cb`用于处理导航任务，其接收形参`server_goal_handler`，通过该参数可以获取客户端发送的目标数据，并向客户端反馈导航状态。`detach()`函数用于将子线程与主线程分离，从而使得子线程可以独立运行。

在服务端节点实现中，使用了 PID 控制器用于调节机器人速度，其实现代码如下所示，见[tools.hpp](./src/tutorial/go2_tutorial/include/toos.hpp)。

##### 6.3.3.2 客户端节点实现

在功能包[go2_tutorial](./src/tutorial/go2_tutorial/)的[src](./src/tutorial/go2_tutorial/src/)目录下，新建并编辑 C++ 文件[go2_nav_client.cpp](./src/tutorial/go2_tutorial/src/go2_nav_client.cpp)。

注意客户端节点类构造函数的写法：

```c++
Go2NavClient(const rclcpp::NodeOptions &options = rclcpp::NodeOptions()) : Node("go2_nav_client", options)
```

以及动作客户端对象的创建方式：

```c++
rclcpp_action::Client<go2_tutorial_inter::action::Nav>::SharedPtr action_client_;
...
this->action_client_ = rclcpp_action::create_client<go2_tutorial_inter::action::Nav>(this, "/nav");
```

其中`/nav`为在动作服务端节点中创建的动作服务器名称。

针对动作服务端的三种状态(`GoalCallback`，`CancelCallback`，`AcceptedCallback`)，动作客户端需要对应的实现三个回调函数：

```c++
void goal_response_callback(std::shared_ptr<rclcpp_action::ClientGoalHandle<go2_tutorial_inter::action::Nav>> goal_handle);
void feedback_callback(rclcpp_action::ClientGoalHandle<go2_tutorial_inter::action::Nav>::SharedPtr goal_handle,
                           const std::shared_ptr<const go2_tutorial_inter::action::Nav::Feedback> feedback)；
void result_callback(const rclcpp_action::ClientGoalHandle<go2_tutorial_inter::action::Nav>::WrappedResult &result)
```

其中：

- `goal_response_callback`为目标值回调函数，用于处理服务端对目标请求的响应结果，比如请求被接受或拒绝等；
- `feedback_callback`为连续反馈回调函数，用于处理服务端发送的连续反馈数据，比如剩余距离和偏航角等；
- `result_callback`为最终结果回调函数，用于处理服务端发送的最终响应数据，比如机器人最终坐标等。

##### 6.3.3.3 编写 launch 和 params 文件

在[launch](./src/tutorial/go2_tutorial/launch/)目录下，新建并编辑[go2_nav.launch.py](./src/tutorial/go2_tutorial/launch/go2_nav.launch.py)文件。

在[params](./src/tutorial/go2_tutorial/params/)目录下，新建并编辑[go2_nav_server_params.yaml](./src/tutorial/go2_tutorial/params/go2_nav_server_params.yaml)文件及[go2_nav_client_params.yaml](./src/tutorial/go2_tutorial/params/go2_nav_client_params.yaml)文件。

##### 6.3.3.4 编辑配置文件

编辑[package.xml](./src/tutorial/go2_tutorial/package.xml)，添加如下依赖：

```xml
<depend>rclcpp_action</depend>
<depend>rcl_interfaces</depend>
<depend>tf2</depend>
```

在[CMakeLists.txt](./src/tutorial/go2_tutorial/CMakeLists.txt)中添加如下依赖：

```cmake
find_package(rclcpp_action REQUIRED)
find_package(unitree_go REQUIRED)
find_package(rcl_interfaces REQUIRED)
find_package(tf2 REQUIRED)
add_executable(go2_nav_server src/go2_nav_server.cpp)
add_executable(go2_nav_client src/go2_nav_client.cpp)
target_include_directories(go2_nav_server PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)
target_include_directories(go2_nav_client PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)
target_compile_features(go2_nav_server PUBLIC c_std_99 cxx_std_17)
target_compile_features(go2_nav_client PUBLIC c_std_99 cxx_std_17)
ament_target_dependencies(
        go2_nav_server
        "rclcpp"
        "nav_msgs"
        "geometry_msgs"
        "go2_tutorial_inter"
        "rclcpp_action"
        "tf2"
)
ament_target_dependencies(
        go2_nav_client
        "rclcpp"
        "nav_msgs"
        "geometry_msgs"
        "go2_tutorial_inter"
        "rclcpp_action"
        "tf2"
        "rcl_interfaces"
)
install(TARGETS ... go2_nav_server go2_nav_client
        DESTINATION lib/${PROJECT_NAME})
```

其中:

- `rcl_interfaces`主要用于订阅参数服务端节点的参数变更事件，从而实现客户端参数的动态调整。
- `tf2`主要用于位姿变换计算，比如将目标点从地图坐标系转换到机器人坐标系等。

##### 6.3.3.5 编译并执行功能包

终端中进入工作空间，编译功能包：

```bash
colcon build --packages-select go2_tutorial
```

执行功能包：

```bash
source ./install/setup.bash
ros2 launch go2_tutorial go2_nav.launch.py
```

执行指令后，Go2 驱动启动，且导航服务端和客户端就绪。

在另一个终端中，执行如下指令修改客户端目标点参数：

```bash
source ./install/setup.bash
rqt
```

Go2 开始导航，并连续反馈剩余距离，到达目标点后会结束导航，并返回停止坐标。

#### 6.3.4 Python 导航案例实现

##### 6.3.4.1 服务端节点实现

在功能包[go2_tutorial_py](./src/tutorial/go2_tutorial_py/)的[go2_tutorial_py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/)目录下，新建并编辑[go2_nav_server_py.py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/go2_nav_server_py.py)文件。

##### 6.3.4.2 客户端节点实现

在功能包[go2_tutorial_py](./src/tutorial/go2_tutorial_py/)的[go2_tutorial_py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/)目录下，新建并编辑[go2_nav_client_py.py](./src/tutorial/go2_tutorial_py/go2_tutorial_py/go2_nav_client_py.py)文件。

##### 6.3.4.3 编写 launch 和 params 文件

在[launch](./src/tutorial/go2_tutorial_py/launch/)目录下，新建并编辑[go2_nav_py.launch.py](./src/tutorial/go2_tutorial_py/launch/go2_nav_py.launch.py)文件。

在[params](./src/tutorial/go2_tutorial_py/params/)目录下，新建并编辑[go2_nav_server_py_params.yaml](./src/tutorial/go2_tutorial_py/params/go2_nav_server_py_params.yaml)文件及[go2_nav_client_py_params.yaml](./src/tutorial/go2_tutorial_py/params/go2_nav_client_py_params.yaml)文件。

##### 6.3.4.4 编辑配置文件

在[package.xml](./src/tutorial/go2_tutorial_py/package.xml)中添加如下依赖：

```xml
<depend>tf_transformations</depend>
```

注意，Python 版本的 TF 库名称为`tf_transformations`，且不需要引用`rcl_interfaces`及`rclpy_action`，因为在 python 版本中，这两个库会被自动包含。

在[setup.py](./src/tutorial/go2_tutorial_py/setup.py)中添加如下依赖：

```python
    entry_points={
        "console_scripts": [
            ...,
            "go2_nav_server_py = go2_tutorial_py.go2_nav_server_py:main",
            "go2_nav_client_py = go2_tutorial_py.go2_nav_client_py:main",
        ],
    },
```

##### 6.3.4.5 编译并执行功能包

编译和执行同 C++ 实现[6.3.3.5 编译并执行功能包](#6335-编译并执行功能包)。

## 第七章 激光雷达建图与导航

### 7.1 Mid360 激光雷达配置

#### 7.1.1 Mid360 SDK2 安装

参考[Livox SDK2](https://github.com/Livox-SDK/Livox-SDK2/blob/master/README.md)

终端中执行如下指令安装依赖：

```bash
sudo apt install cmake
```

编译 Livox SDK2 并安装至系统环境：

```bash
git clone https://github.com/Livox-SDK/Livox-SDK2.git
cd ./Livox-SDK2/
mkdir build
cd build
cmake .. && make -j
sudo make install
```

在`~/.bashrc`中配置 Livox SDK2 环境变量：

```text
## Livox SDK2 START ##
export LD_LIBRARY_PATH=${LD_LIBRARY_PATH}:/usr/local/lib
## Livox SDK2 END ##
```

#### 7.1.2 Mid360 ROS2 驱动安装

参考[Livox ROS2 Driver](https://github.com/Livox-SDK/livox_ros_driver2?tab=readme-ov-file)

下载驱动仓库：

```bash
git clone https://github.com/Livox-SDK/livox_ros_driver2.git ws_livox/src/livox_ros_driver2
```

编译驱动：

```bash
cd ./ws_livox/src/livox_ros_driver2
source /opt/ros/humble/setup.sh
./build.sh humble
```

#### 7.1.3 LivoxViewer2 安装

在[Livox Download Center](https://www.livoxtech.com/downloads)下载 ubuntu 版本的 LivoxViewer2 软件包，解压后双击运行。

#### 7.1.4 Mid360 网络连接配置

首先将连接 Mid360 的网卡设置为静态 IP。在上述内容中为了连接 Go2，已经将网卡网段设置为`192.168.123.222`。由于 Mid360 默认 IP 地址为`192.168.1.103`，为了使 LivoxViewer2 能够连接到 Mid360，需要将网卡 IP 地址修改至`192.168.1.xxx`网段，子网掩码为`255.255.255.0`。重新连接网卡后，打开 LivoxViewer2 软件，点击左上角的`Connect`按钮，选择`Mid-360`，然后点击`Connect`按钮，即可连接 Mid360。

在`settings`中，修改 Mid360 的网络配置，如下图所示：

<p align="center">
   <img src="readme_image/16.png" alt="Mid360网络配置" style="width: 60%">
</p>

之后将网卡 IPv4 地址修改回`192.168.123.222`，子网掩码为`255.255.255.0`。重新连接网卡后，即可在 LivoxViewer2 软件中查看 Mid360 的点云数据。

#### 7.1.5 Mid360 ROS2 驱动配置

Livox ROS2 驱动中包含如下启动文件：

<a id="livox_ros2_launch_file_table"></a>

|     启动文件名称     | 描述                                                                      |
| :------------------: | ------------------------------------------------------------------------- |
|  `rviz_HAP.launch`   | 连接 HAP 固态雷达，并发布 `pointcloud2` 数据，自动加载 rviz               |
|   `msg_HAP.launch`   | 连接 HAP 固态雷达，并发布 livox 自定义点云数据                            |
| `rviz_MID360.launch` | 连接 Mid360 雷达，并发布 `pointcloud2` 数据，自动加载 rviz                |
| `msg_MID360.launch`  | 连接 Mid360 雷达，并发布 livox 自定义点云数据                             |
| `rviz_mixed.launch`  | 连接 HAP 固态雷达和 Mid360 雷达，并发布 `pointcloud2` 数据，自动加载 rviz |
|  `msg_mixed.launch`  | 连接 HAP 固态雷达和 Mid360 雷达，并发布 livox 自定义点云数据              |

这里使用通用`pointcloud2`格式进行点云数据传输，因此选择`rviz_MID360.launch`启动文件。

修改`./ws_livox/livox_ros_driver2/launch_ROS2/rviz_MID360_launch.py`启动文件：

```python
...
################### user configure parameters for ros2 start ###################
xfer_format   = 0    # 0-Pointcloud2(PointXYZRTL), 1-customized pointcloud format
multi_topic   = 0    # 0-All LiDARs share the same topic, 1-One LiDAR one topic
data_src      = 0    # 0-lidar, others-Invalid data src
publish_freq  = 20.0 # freqency of publish, 5.0, 10.0, 20.0, 50.0, etc.
output_type   = 0
frame_id      = 'livox_frame'
lvx_file_path = '/home/livox/livox_test.lvx'
cmdline_bd_code = 'livox0000000001'
...
```

其中：

<a id="livox_ros2_launch_parameters_table"></a>

|      参数      | 描述                                                                                                                                                                                              | 初始值 |
| :------------: | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | :----: |
| `publish_freq` | <p>设置浮点型点云数据发布频率</p><p>建议 5.0，10.0，20.0，50.0 等</p><p>最大发布频率 100Hz</p>                                                                                                    | `10.0` |
| `multi_topic`  | <p>设置雷达设备是否使用独立话题发布点云数据</p><p>0: 所有雷达设备使用相同话题发布点云数据</p><p>1: 每个雷达数倍使用独立话题发布点云数据</p>                                                       |  `0`   |
| `xfer_format`  | <p>设置点云数据格式</p><p>0: Livox`pointcloud2`(`PointXYZRTLT`)点云格式</p><p>1: Livox 自定义点云格式</p><p>2: 标准`pointcloud2`(`pcl:PointXYZI`)点云格式(`PCL`库，仅适用于 ROS，ROS2 不推荐)</p> |  `0`   |

修改雷达配置文件`./ws_livox/livox_ros_driver2/config/MID360_config.json`，根据上述 IP 定义配置：

```json
{
  "lidar_summary_info": {
    "lidar_type": 8
  },
  "MID360": {
    "lidar_net_info": {
      "cmd_data_port": 56100,
      "push_msg_port": 56200,
      "point_data_port": 56300,
      "imu_data_port": 56400,
      "log_data_port": 56500
    },
    "host_net_info": {
      "cmd_data_ip": "192.168.123.222",
      "cmd_data_port": 56101,
      "push_msg_ip": "192.168.123.222",
      "push_msg_port": 56201,
      "point_data_ip": "192.168.123.222",
      "point_data_port": 56301,
      "imu_data_ip": "192.168.123.222",
      "imu_data_port": 56401,
      "log_data_ip": "",
      "log_data_port": 56501
    }
  },
  "lidar_configs": [
    {
      "ip": "192.168.123.103",
      "pcl_data_type": 1,
      "pattern_mode": 1,
      "extrinsic_parameter": {
        "roll": 0.0,
        "pitch": 0.0,
        "yaw": 0.0,
        "x": 0,
        "y": 0,
        "z": 0
      }
    }
  ]
}
```

其中：

<a id="mid360_ros2_driver_parameters_table"></a>

|                参数                 | 数据类型 | 描述                                                                                                                |    初始值     |
| :---------------------------------: | :------: | ------------------------------------------------------------------------------------------------------------------- | :-----------: |
|                `ip`                 | `String` | 雷达 IP 地址                                                                                                        | 192.168.1.100 |
|           `pcl_data_type`           |  `Int`   | <p>发布点云数据分辨率</p><p>1: 笛卡尔坐标系数据(32bits)</p><p>2: 笛卡尔坐标系数据(16bits)</p><p>3: 球坐标系数据</p> |      `1`      |
|           `pattern_mode`            |  `Int`   | <p>空间扫描模式</p><p>0: 非重复扫描模式</p><p>2: 重复扫描模式</p><p>3: 重复扫描模式(低扫描率)</p>                   |      `0`      |
| `blind_spot_set`(仅限 HAP 固态雷达) |  `Int`   | 设置盲区范围: 50~200cm                                                                                              |     `50`      |
|        `extrinsic_parameter`        |          | 设置雷达外参，`roll`、`pitch`、`yaw`数据为`float`类型，`x`、`y`、`z`数据为`Int`类型                                 |               |

#### 7.1.6 驱动编译

在终端中进入`livox_ros_driver2`文件夹，编译 Livox ROS2 驱动：

```bash
./build.sh humble
```

#### 7.1.7 配置 Livox ROS2 系统环境变量

在`~/.bashrc`中配置 Livox ROS2 驱动环境变量：

```text
## Livox Driver initialize START ##
echo "Livox ROS Initialized!"
source ~/Code/ws_livox/install/setup.bash
## Livox Driver initialize END ##
```

#### 7.1.8 Mid360 点云数据测试

编译

在终端中进入工作空间根目录，执行如下指令启动 Mid360 ROS2 驱动：

```bash
source ../../install/setup.bash
ros2 launch livox_ros_driver2 rviz_MID360_launch.py
```

点云数据如下所示：

<p align="center">
   <img src="readme_image/17.png" alt="Mid360点云数据" style="width: 80%">
</p>

如图所示，Mid360 发布的点云数据话题名称为`/livox/lidar`，消息类型为`sensor_msgs/msg/PointCloud2`；坐标系为`livox_frame`(该坐标系可在启动文件中进行修改)；IMU 数据话题名称为`/livox/imu`，消息类型为`sensor_msgs/msg/Imu`。

### 7.2 基于 FastLIO2 的激光雷达建图

上述内容用于发布`pointcloud2`格式的点云数据，主要用于`nav2`导航。而`FastLIO2`算法默认使用 Livox 的自定义数据类型，要发布 Livox 自定义格式的点云数据，可以使用`msg_MID360.launch`启动文件(配置同上)。也可以通过做数据类型桥接的方式实现。

#### 7.2.1 FastLIO2 仓库下载

官方仓库地址：[FastLIO2](https://github.com/hku-mars/FAST_LIO)。由于其默认使用 ROS1，因此需要对其进行 ROS2 适配。

使用社区 ROS2 适配版本：[FastLIO2-ROS2](https://github.com/liangheming/FASTLIO2_ROS2)。

在终端中执行如下指令下载适配版本：

```bash
git clone https://github.com/liangheming/FASTLIO2_ROS2.git
```

#### 7.2.2 配置 Eigen

一般在完成上述环境搭建的过程中，已经在系统环境中配置了`Egien`。如果没有，在终端中执行如下指令安装 Eigen：

```bash
sudo apt install -y libeigen3-dev
```

#### 7.2.3 配置 PCL

在终端中执行如下指令安装 PCL：

```bash
sudo apt update
sudo apt install -y libpcl-dev
```

#### 7.2.4 配置 Sophus

在终端中执行如下指令下载并编译 Sophus：

```bash
git clone https://github.com/strasdat/Sophus.git
cd Sophus
git checkout 1.22.10
mkdir build && cd build
cmake .. \
  -DSOPHUS_USE_BASIC_LOGGING=ON \
  -DBUILD_SOPHUS_TESTS=OFF \
  -DSOPHUS_BUILD_TESTS=OFF
make -j$(nproc)
sudo make install
sudo ldconfig
```

其中：

- 新版本的`Sophus`依赖 fmt，可以在 CMakeLists.txt 中添加 add_compile_definitions(SOPHUS_USE_BASIC_LOGGING)去除，否则会报错；
- 编译时需要关闭测试选项，否则会报错。

#### 7.2.5 配置 GTSAM

在终端中执行如下指令下载并编译 GTSAM：

```bash
git clone https://github.com/borglab/gtsam.git
cd gtsam
mkdir build && cd build
cmake .. -DGTSAM_BUILD_WITH_MARCH_NATIVE=OFF
make -j$(nproc)
sudo make install
sudo ldconfig
```

#### 7.2.6 FastLIO2 ROS2 适配版本编译

在终端中进入`FASTLIO2_ROS2`的工作空间根目录，编译 FastLIO2 ROS2 适配版本：

```bash
colcon build
```

将编译生成`fastlio2`、`pgo`、`localizer`以及`hba`四个功能包。

#### 7.2.7 FastLIO2 点云建图测试

在终端中进入`FASTLIO2_ROS2`的`fastlio2`工作空间根目录，执行如下指令启动 FastLIO2：

```bash
source ./install/setup.bash
ros2 launch fastlio2 lio_launch.py
```

点云建图效果如下所示：

<p align="center">
   <img src="readme_image/18.png" alt="FastLIO2点云建图" style="width: 80%">
</p>

#### 7.2.8 基于回环检测的闭环优化

进入`fastlio2`工作空间目录，修改配置文件`./config/lio.yaml`如下所示：

```yaml
imu_topic: /livox/imu # IMU话题
lidar_topic: /livox/lidar # 点云话题
body_frame: body # 机体坐标系(滤波器内部坐标系)
world_frame: odom # 世界坐标系
print_time_cost: false # 打印每一帧处理耗时

lidar_filter_num: 2 # 点云下采样强度(越大点云越稀疏)
lidar_min_range: 0.5 # 最小有效距离(小于该距离的点云将被滤除)
lidar_max_range: 30.0 # 最大有效距离(大于该距离的点云将被滤除)
scan_resolution: 0.15 # 单针点云voxel滤波分辨率(值越小点云越密集，处理越慢)
map_resolution: 0.2 # 地图voxel滤波分辨率(值越小点云越密集，处理越慢)

cube_len: 300 # 局部地图立方体边长(超出该范围的点云将被滤除)
det_range: 25 # 有效特征搜索半径(超出该范围的点云不参与匹配)
move_thresh: 0.4 # 位移阈值(移动超过该距离才会触发新的点云匹配)

# ESKF噪声模型(值越大，越信任雷达，反之越信任IMU)
na: 0.01 # 加速度噪声
ng: 0.01 # 角速度噪声
nba: 0.0001 # 加速度偏置随机游走噪声
nbg: 0.0001 # 角速度偏置随机游走噪声

imu_init_num: 20 # 静止初始化IMU的帧数(超过该帧数后开始融合IMU，用来估计初始偏置和重力方向)
near_search_num: 8 # 最近邻搜索点数(用于点云匹配)
ieskf_max_iter: 8 # ESKF最大迭代次数(越大精度越高，处理越慢)

gravity_align: true # 启用重力对齐(启用后可自动校正IMU安装误差)
esti_il: false # 启用激光雷达内参估计(启用后可自动校正激光雷达外参误差)

# 外参矩阵
r_il: [1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0] # IMU -> Lidar旋转矩阵
t_il: [0.0, 0.0, 0.0] # IMU -> Lidar平移向量

lidar_cov_inv: 1000.0 # 雷达测量权重(点云协方差矩阵的逆，值越大越信任点云，反之越信任IMU)
```

为了方便坐标系管理，这里将`world_frame`设置为`odom`，同时也需要修改`fastilo2`功能包中的源文件`./fastlio2/src/lio_node.cpp`，将其中的`world_frame`修改为`odom`：

```c++
std::string world_frame = "odom";
```

进入`pgo`工作空间目录，修改配置文件`./config/pgo.yaml`如下所示：

```yaml
cloud_topic: /fastlio2/body_cloud # 用来回环匹配的点云话题
odom_topic: /fastlio2/lio_odom #  前端里程计位姿话题
map_frame: map # PGO输出的全局坐标系
local_frame: odom # 前端里程计所在的局部坐标系

key_pose_delta_deg: 10 # 关键帧旋转阈值(单位: 度，旋转超过阈值触发新的关键帧)
key_pose_delta_trans: 0.5 # 关键帧位移阈值(单位: 米，位移超过阈值触发新的关键帧)
loop_search_radius: 1.0 # 回环检测搜索半径(单位: 米，在该范围内寻找回环历史候选帧)
loop_time_tresh: 60.0 # 回环检测时间阈值(单位: 秒，小于时间差的帧不参与回环检测)
loop_score_tresh: 0.15 # 回环检测分数阈值(单位: 米，回环匹配分数小于该值则认为检测到回环)
loop_submap_half_range: 5 # 构建回环子地图范围(单位: 米，构建半径为 10 米的子地图用于回环匹配)
submap_resolution: 0.1 # 回环子地图voxel滤波分辨率(单位: 米，值越小点云越密集，处理越慢)
min_loop_detect_duration: 5.0 # 回环连续成立的最短时间(单位: 秒，连续检测到回环超过阈值认为回环成立)
```

同理修改`pgo`功能包中的源文件`./pgo/src/pgo_node.cpp`，将其中的`local_frame`修改为`odom`：

```c++
std::string local_frame = "odom";
```

进入`FASTLIO2_ROS2`工作空间根目录，重新编译`fastlio2`和`pgo`功能包：

```bash
colcon build --packages-select fastlio2 pgo
source ./install/setup.bash
```

启动 Mid360 消息发布及回环优化：

```bash
ros2 launch livox_ros_driver2 msg_MID360_launch.py
ros2 launch pgo pgo_launch.py
```

rosbag 记录：

```bash
ros2 bag record /livox/lidar /livox/imu -o ~/map/run
```

注意：<u><strong>建图过程中，确保移动速度适中且均匀，避免过快或剧烈转向，保证 rviz2 中的黄点(回环监测点)均匀分布在里程计轨迹的链路上。在进入新的区域(尤其是转角处、高度变换处)时，适当减慢速度以确保点云数据的完整性和连续性，且在进入前多做平移和旋转操作，以增加环境特征点的覆盖率，从而提高回环检测的成功率。在进入狭窄空间时，建议降低移动速度，避免因速度过快导致的点云数据缺失或畸变</strong></u>。

在构建完成后，保存点云地图：

```bash
ros2 service call /pgo/save_maps interface/srv/SaveMaps "{file_path: '/home/wizard/map/saved_original_map', save_patches: true}"
```

进入该目录，转换点云格式并使用`CloudCompare`查看：

```bash
pcl_pcd2ply map.pcd map.ply
CloudCompare map.ply
```

建图效果如下所示：

<p align="center">
   <img src="readme_image/19.png" alt="FastLIO2闭环优化建图" style="width: 80%">
</p>

### 7.3 基于先验地图及里程计重定位的的 Go2 全局定位

#### 7.3.1 里程计重定位

使用上述保存的`pcd`点云地图，结合`FASTLIO2_ROS2`工作空间中的`localizer`功能包，实现基于先验地图的里程计重定位。

#### 7.3.2 FasLIO2 重定位

##### 7.3.2.1 localizer 功能包介绍

`localizer`功能包用于基于先验地图的里程计重定位。其主要功能包括：

- 基于点云配准的里程计重定位：通过将实时点云与先验地图进行配准，计算出当前位姿，实现里程计的重定位功能。
- 粗配准与精配准相结合：采用两阶段的点云配准方法，先进行粗配准以快速估计位姿，然后通过精配准进一步
- 发布重定位结果，即：`map -> odom`的变换关系。

功能包的`launch`文件，由于同时也启动了`fastlio2`功能包，因此也输出了`odom -> body`的变换关系。结合两者即可得到`map -> odom -> body`的全局定位结果。

##### 7.3.2.2 localizer 配置文件修改

在`FASTLIO2_ROS2`工作空间目录，修改`localizer`功能包中的配置文件`./config/localizer.yaml`如下所示：

```yaml
cloud_topic: /fastlio2/body_cloud # fastlio2输出的用来匹配的点云话题
odom_topic: /fastlio2/lio_odom # fastlio2输出的里程计位姿话题
map_frame: map # 先验地图坐标系
local_frame: odom # fastlio2所在的局部坐标系(也就是livox_frame)
update_hz: 1.0 # 重定位更新频率(单位: Hz)

rough_scan_resolution: 0.25 # 粗配准点云下采样分辨率(值越小点云越密集，处理越慢)
rough_map_resolution: 0.25 # 粗配准地图下采样分辨率(值越小点云越密集，处理越慢)
rough_max_iteration: 5 # 粗配准最大迭代次数(越大精度越高，处理越慢)
rough_score_thresh: 0.2 # 粗配准分数阈值(配准分数小于该值则认为配准失败)

refine_scan_resolution: 0.1 # 精配准点云下采样分辨率(值越小点云越密集，处理越慢)
refine_map_resolution: 0.1 # 精配准地图下采样分辨率(值越小点云越密集，处理越慢)
refine_max_iteration: 10 # 精配准最大迭代次数(越大精度越高，处理越慢)
refine_score_thresh: 0.1 # 精配准分数阈值(配准分数小于该值则认为配准失败)
```

由于`fastlio2`功能包中已经将`world_frame`设置为`odom`，因此这里的`local_frame`也设置为`odom`。同时也需要修改`localizer`功能包中的源文件`./localizer/src/localizer_node.cpp`，将其中的`local_frame`修改为`odom`：

```c++
std::string local_frame = "odom";
```

##### 7.3.2.3 localizer 功能包编译

在终端中进入`FASTLIO2_ROS2`的工作空间根目录，编译`localizer`功能包：

```bash
colcon build --packages-select localizer
source ./install/setup.bash
```

##### 7.3.2.4 localizer 功能包启动

启动 Mid360 消息发布节点：

```bash
ros2 launch livox_ros_driver2 msg_MID360_launch.py
```

在`FASTLIO2_ROS2`工作空间根目录，执行如下指令启动`localizer`功能包：

```bash
ros2 launch localizer localizer_launch.py
```

##### 7.3.2.5 设置重定位初始值

在终端中执行如下指令加载先验地图，并设置重定位初始值：

```bash
ros2 service call /localizer/relocalize interface/srv/Relocalize "{"pcd_path": "/home/wizard/map/saved_original_map_5/map.pcd", "x": 0.0, "y": 0.0, "z": 0.0, "yaw": 0.0, "pitch": 0.0, "roll": 0.0}"
```

初始值根据实际情况设置，也就是`body`在`map`坐标系下的大概初始位置(如果 Go2 在启动`localizer`功能包的时候，大概在之前建图的起点位置时，可以将初始值设置为`0.0`)。

##### 7.3.2.6 检查重定位结果

在终端中执行如下指令，查看`localizer`功能包发布的重定位结果：

```bash
ros2 service call /localizer/relocalize_check interface/srv/IsValid "{"code": 0}"
```

##### 7.3.2.7 定位效果查看

定位效果如下所示：

<p align="center" style="display:flex; justify-content:center; gap:12px;">
  <img src="readme_image/20.png" alt="图1" style="width: 48%;">
  <img src="readme_image/21.png" alt="图2" style="width: 48%;">
</p>

### 7.4 基于 FastLIO2 的 Nav2 导航

在`Nav2`中，关键的坐标系包括：

- `map`：全局坐标系；
- `odom`：局部坐标系；
- `base_link`：机器人机体坐标系。

其中`map -> odom`是对里程计进行的矫正。在启动时，`odom`在`map`下的位置就代表了机器人在全局坐标系`map`下的位置，而后续的`map -> odom`变换则是对`odom`里程计漂移的修正，从而保证机器人在`map`下的位置准确。因此在`rviz`中可以看到`map`坐标系是静止不动的，而`odom`坐标系在`map`坐标系下动态连续的小幅变化。

#### 7.4.1 融合全局定位与机器人低层状态

由于上述`localizer`功能包已经发布了`map -> odom -> body`的变换关系，因此可以把该 TF 树用于`nav2`导航。

这里并没有使用先前章节中在`go2_driver`功能包中发布的`odom`里程计以及`go2`的 IMU 数据，原因在于：

- 跨设备的里程计融合可能会引入额外的误差，影响导航精度；
- 处理多个数据将增加系统复杂度，降低实时性。

在实测过程中，使用静态外参将`body`绑定到`base`会产生“果冻”现象，也就是雷达点云在 Go2 运动过程中，激光雷达点云会出现整体摆动的超调现象。Go2 发布的`\odom`里程计与`\fastlio2\body_cloud`之间时间戳存在一定的差异，并且处理延时也会引入额外的误差，导致点云数据在运动过程中出现摆动现象。因此，便直接使用`body`作为导航的基础坐标系。

因此，`nav2`定位的 TF 树如下所示：

`map -> odom -> body -> base`

其中：

- `map -> odom`由`localizer`功能包发布；
- `odom -> body`由`fastlio2`功能包发布；
- `body -> base`为静态变换，可通过 tf 静态变换或修改 urdf 文件实现。

除此之外，由于`nav2`是平面导航，因此不关注`base`的三维信息，只关注`xoy`平面的信息，因此还需要定义一个`base_footprint`坐标系，用于表示机器人在平面上的位置和朝向。`base_footprint`坐标系可以通过`base`坐标系投影到地面实现，也就是启动一个 TF 发布节点，只将`base`坐标系在`odom`坐标系下的`x`、`y`、`yaw`信息发布为`base_footprint`坐标系。

结合`localizer`、`fastlio2`以及`livox_ros_driver2`的配置文件可知，`nav2`中配置的对应坐标系应为：

|    `nav2`TF 树     |    对应坐标系    |
| :----------------: | :--------------: |
|   `global_frame`   |      `map`       |
|    `odom_frame`    |      `odom`      |
| `robot_base_frame` | `base_footprint` |

其中`base_footprint`应由`odom -> body -> base`解算的`base`在`odom`坐标系下 xoy 面投影得到。

在`localizer`功能包运行过程中，使用如下指令可以验证对应关系：

```bash
ros2 run tf2_ros tf2_echo map lidar
ros2 run tf2_ros tf2_echo lidar body
```

如果看到`map -> odom`只是小幅变化，而`odom -> body`在 Go2 运动过程中变化较大，则说明 TF 树对应正确。

#### 7.4.2 融合全局定位与机器人低层状态

##### 7.4.2.1 go2_driver 功能包修改

在[go2_driver](./src/base/go2_avoid/)功能包中，修改[driver.cpp](./src/base/go2_driver/src/driver.cpp)文件，关闭`\odom`里程计数据发布，注释如下代码行：

```cpp
// odom_frame_ = this->get_parameter("odom_frame").as_string();
// mode_sub_ = this->create_subscription<unitree_go::msg::SportModeState>(
//     "/lf/sportmodestate", 10, std::bind(&Driver::mode_cb, this, _1));
// odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("odom", 10);
// void mode_cb(const unitree_go::msg::SportModeState::SharedPtr mode)
// {
//  ....
// }
```

修改[driver.launch.py](./src/base/go2_driver/launch/driver.launch.py)文件：

```python
def generate_launch_description():
    ...
    mid360_driver_pkg = get_package_share_directory("livox_ros_driver2")
    ...

    return LaunchDescription(
        [
          ...
          # Node(
          #     package="tf2_ros",
          #     executable="static_transform_publisher",
          #     arguments=["--frame-id", "radar", "--child-frame-id", "utlidar_lidar"],
          # ),
          IncludeLaunchDescription(
              launch_description_source=PythonLaunchDescriptionSource(
                  launch_file_path=os.path.join(
                      mid360_driver_pkg, "launch_ROS2", "msg_MID360_launch.py"
                  )
              ),
          ),
          ...
        ]
      )
```

同时修改[driver_params.yaml](./src/base/go2_driver/params/driver_params.yaml)文件，注释如下代码行：

```yaml
# odom_frame: odom
```

修改 rviz2 配置文件，见[display.rviz](./src/base/go2_driver/rviz/display.rviz)。

##### 7.4.2.2 go2_description 功能包修改

修改[go2_description](./src/base/go2_description/)功能包中的 Go2 URDF 定义文件[go2_description.urdf](./src/base/go2_description/urdf/go2_description.urdf)，添加对`body`坐标系的定义，同时为了性能，关闭 Go2 自身雷达`radar`：

```xml
<?xml version="1.0" encoding="utf-8"?>
<robot
  name="go2_description">
  <link name="body"/>
  <joint name="body_to_base" type="fixed">
    <parent link="body"/>
    <child link="base"/>
    <origin xyz="-0.157 0 -0.146" rpy="0 -0.209439510 0"/>
  </joint>
  ...
  <!-- <link
    name="radar">
    <inertial>
      <origin
        xyz="0 0 0"
        rpy="0 0 0" />
      <mass
        value="0" />
      <inertia
        ixx="0"
        ixy="0"
        ixz="0"
        iyy="0"
        iyz="0"
        izz="0" />
    </inertial>
  </link>
  <joint
    name="radar_joint"
    type="fixed">
    <origin
      xyz="0.28945 0 -0.046825"
      rpy="0 2.8782 0" />
    <parent
      link="base" />
    <child
      link="radar" />
    <axis
      xyz="0 0 0" />
  </joint> -->
```

`body -> base`的外参根据实际安装位置进行修改。

##### 7.4.2.3 创建 basefootprint 功能包

在[map](./src/map/)目录下，执行如下指令创建[basefootprint](./src/map/basefootprint/)功能包：

```bash
ros2 pkg create basefootprint --build-type ament_cmake --dependencies rclcpp tf2 tf2_ros geometry_msgs --node-name base_footprint_publisher
```

编辑[base_footprint_publisher.cpp](./src/map/basefootprint/src/base_footprint_publisher.cpp)文件。该节点主要用于发布`base_footprint`坐标系的 TF 树。`base_footprint`坐标系通过将`base`坐标系在`odom`坐标系下的`x`、`y`、`yaw`信息投影得到。主要用于`nav2`平面导航。由于已经添加了 tf 链，因此`base_footprint`可以自动解算`map -> base_footprint`以及`odom -> base_footprint`。

##### 7.4.2.4 创建 go2_localizer 功能包

在[map](./src/map/)目录下，执行如下指令创建[go2_localizer](./src/map/go2_localizer/)功能包：

```bash
colcon create pkg go2_localizer --build-type ament_cmake
```

创建[go2_localizer_launch.py](./src/map/go2_localizer/launch/go2_localizer.launch.py)文件：

```python
mkdir -p ./go2_localizer/launch
touch .go2_localizer/launch/go2_localizer.launch.py
```

修改[package.xml](./src/map/go2_localizer/package.xml)文件，添加依赖：

```xml
<depend>ros2launch</depend>
```

##### 7.4.2.5 编译并执行功能包

在终端中进入工作空间根目录，编译[go2_driver](./src/base/go2_driver/)、[go2_description](./src/base/go2_description/)、[basefootprint](./src/map/basefootprint/)以及[go2_localizer](./src/map/go2_localizer/)功能包：

```bash
colcon build --packages-select go2_driver go2_description go2_localizer
source ./install/setup.bash
```

执行[go2_localizer](./src/map/go2_localizer/)功能包：

```bash
ros2 launch go2_localizer go2_localizer.launch.py
```

测试结果如下所示：

<a id="localizer_test_gif"></a>

![Go2定位测试](./readme_image/22.gif)

#### 7.4.3 制作 2D 栅格化地图

将上述保存的点云地图转换为`ply`格式后，使用`CloudCompare`软件打开该点云地图，并进行精修操作：

1. 删除离群点和噪声点；
2. 使用裁剪工具裁剪出需要的区域；
3. 生成二维栅格化地图。

##### 7.4.3.1 点云基础属性

在`CloudCompare`中，选中点云地图，在下方的`Properties`面板中，查看并修改点云的基础属性：

<p align="center" style="display:flex; justify-content:center; gap:12px;">
  <img src="readme_image/23.png" alt="图1" style="width: 48%;">
  <img src="readme_image/24.png" alt="图2" style="width: 48%;">
</p>

- `Color Scale`选项中，根据不同标量场配置点云的颜色映射方式(由于要使用二维栅格化地图，一般需要做二值化处理，因此可以先选择`Grey`灰度图，映射值为高度值`Z`)；
- `SF display params`选项中，调整点云显示范围及颜色映射范围。

选中点云，按`F2`键，可以修改点云名称，避免修改过程中。由于每次裁剪都会生成新的点云对象并添加后缀，因此过长名称很容易导致混乱和难以保存操作。

左侧视角工具栏中，选择`+`图标可以重新配置旋转中心，`auto`选项可以自动选择点云质心作为旋转中心；也可选择相机视角，方便操作。

<p align="center">
   <img src="readme_image/25.png" alt="视角工具栏" style="width: 3%">
</p>

点击`Edit -> Scalar Fields -> Export Coordinate(s) to SF(s)`，可以将某个标量场设置为点云的坐标轴，从而方便查看点云在该坐标轴下的分布情况。

##### 7.4.3.2 裁剪高度

由于`Nav2`导航只关注二维平面信息，因此需要裁剪掉过高或过低的点云数据。选择上方工具栏中的`Edit -> Crop`，手动设置`Z`轴裁剪高度：

<p align="center">
   <img src="readme_image/26.png" alt="裁剪高度" style="width: 50%">
</p>

如果不确定地板高度，可以先使用点捕捉工具，点选地板位置点云，查看其`Z`轴高度值：

<p align="center">
   <img src="readme_image/27.png" alt="点捕捉工具" style="width: 80%">
</p>

也可通过上述`Export Coordinate(s) to SF(s)`功能，将`Z`轴高度值导出为标量场，以标量场`Z`进行裁剪：`Edit -> Scalar Fields -> Filter by Value`。

##### 7.4.3.3 删除离群点和噪声点

选择上方工具栏中的`Tools -> Clean -> Noisefilter`，根据点云的标量场进行离群点和噪声点的删除，系统会自动预设参数：

<p align="center">
   <img src="readme_image/28.png" alt="删除离群点和噪声点" style="width: 45%">
</p>

也可使用`Segment`工具手动使用：

<p align="center">
   <img src="readme_image/29.png" alt="Segment工具" style="width: 35%">
</p>
<p align="center">
   <img src="readme_image/30.png" alt="Segment工具" style="width: 80%">
</p>

该工具通过手动画出边框分割点云，执行后会生成两个新的点云对象，分别为闭合区域内和闭合区域外的点云。该工具同样用于分割点云并为其添加标签，用于构建数据集或地图语义信息。

##### 7.4.3.4 生成二维栅格化地图

选择上方工具栏中的`Tools -> Projection -> Rasterize (and contour plot)`，配置投影面及栅格化参数：

<p align="center">
   <img src="readme_image/31.png" alt="生成二维栅格化地图" style="width: 80%">
</p>

其中：

- `step`：栅格化分辨率，一般设置为`0.05m`或`0.1m`；
- `projection direction`：投影方向，一般选择`Z`轴方向；
- `empty cells`：空单元格处理方式，这里选择`user specified value`，并设置为`1.5`，表示空单元格的高度值为`1.5m`(只是用于区分`free`及`occupied`，因此设置比实际最高点云高即可)，用于后续的二值化处理；

点击`Matrix`生成二维栅格化文本文件[raster_matrix.txt](./map/raster_matrix/QianXi/raster_matrix.txt)。

执行脚本[RasterMatrix2GreyScalePNG.py](./python_tools/RasterMatrix2GreyScalePNG.py)将二维栅格化文本文件转换为灰度图 PNG 文件[map_height.png](./map/raster_height_map/QianXi/map_height.png)；之后执行脚本[Binarized.py](./python_tools/Binarized.py)将灰度图 PNG 文件转换为二值化 PNG 文件[map.png](./map/raster_binarized_map/QianXi/map.png)，如下所示：

<p align="center">
   <img src="./map/raster_binarized_map/QianXi/map.png" alt="二维栅格化二值地图" style="width: 50%">
</p>

##### 7.4.3.5 配置 Nav2 栅格化地图

配置地图配置文件[map.yaml](./map/raster_binarized_map/QianXi/map.yaml)。其中，`origin`参数为中心点偏离位置，根据实际情况进行修改。可以通过在`nav2`中加载二维栅格化地图及先验地图点云，并对比特征角点位置，调整`origin`参数使其对齐。`rviz2`中打印选中点坐标方式如下：

在终端中执行如下指令，打印点击点信息：

```bash
ros2 topic echo /clicked_point
```

之后分别在`rviz2`中点击二维栅格化地图及先验地图点云中的同一特征角点，记录其坐标值，并计算出偏移量，从而更新`map.yaml`文件中的`origin`参数。

#### 7.4.4 Nav2 导航

##### 7.4.4.1 创建 go2_nav2 功能包

在[map](./src/map/)目录下，执行如下指令创建[go2_nav2](./src/map/go2_nav2/)功能包：

```bash
colcon create pkg go2_nav2 --build-type ament_cmake
```

新建[launch](./src/map/go2_nav2/launch/)目录，并创建[go2_nav2.launch.py](./src/map/go2_nav2/launch/nav2.launch.py)启动文件。

新建[map](./src/map/go2_nav2/map/)目录，并将上述生成的二维栅格化地图及配置文件复制到该目录下。

配置`rviz`文件，见[display.rviz](./src/base/go2_driver/rviz/display.rviz)。

新建[params](./src/map/go2_nav2/params/)目录，并创建[nav2_params.yaml](./src/map/go2_nav2/params/nav2_params.yaml)配置文件(由于使用`fastlio2 + localizer`的定位方式，因此没有配置`amcl`相关参数)。

##### 7.4.4.2 nav2 配置

配置文件内容中，主要修改以下参数：

- 1 `bt_navigator`节点：

  ```yaml
  bt_navigator: # 行为树导航器参数
    ros__parameters:
      use_sim_time: false # 是否使用仿真时间，对于真实机器人应设置为false
      global_frame: map # 全局坐标系
      robot_base_frame: base_footprint # 机器人机体坐标系
      odom_topic: /fastlio2/lio_odom # 里程计话题
      bt_loop_duration: 10 # 行为树tick周期(ms)，主要影响导航响应速度
      default_server_timeout: 20 # 行为树节点等待时间(s)，等待action server响应的最长时间
      enable_groot_monitoring: false # 是否启用groot监控，用于可视化行为树执行情况
  ```

- 2 `planner_server`节点：

  ```yaml
  planner_server: # 全局路径规划器参数
    ros__parameters:
      use_sim_time: false
      expected_planner_frequency: 5.0 # 期望规划频率(Hz)，影响路径规划器的更新频率
      planner_plugins: ["GridBased"] # 启用的路径规划器插件列表
      GridBased:
        plugin: "nav2_navfn_planner/NavfnPlanner" # 使用Navfn全局路径规划器，基于栅格地图的Dijkstra算法
        tolerance: 0.3 # 规划目标容差(m)，允许的目标位置误差范围
        use_astar: false # 是否使用A*算法进行路径规划，false表示使用Dijkstra算法
        allow_unknown: true # 是否允许路径经过未知区域
  ```

- 3 `controller_server`节点：

  ```yaml
  controller_server: # 局部路径规划器参数
    ros__parameters:
      use_sim_time: false
      controller_frequency: 20.0 # 控制器更新频率(Hz)
      min_x_velocity_threshold: 0.01 # 最小线速度阈值(m/s)
      min_y_velocity_threshold: 0.0 # 最小侧向速度阈值(m/s)
      min_theta_velocity_threshold: 0.01 # 最小角速度阈值(rad/s)
      failure_tolerance: 0.3 # 失败容差(m)，允许的路径偏离范围
      progress_checker_plugin: "progress_checker" # 进度检查器插件
      goal_checker_plugins: ["goal_checker"] # 目标检查器插件列表
      controller_plugins: ["FollowPath"] # 启用的控制器插件列表
      progress_checker:
        plugin: "nav2_controller::SimpleProgressChecker" # 简单进度检查器
        required_movement_radius: 0.5 # 需要移动半径(m)
        movement_time_allowance: 10.0 # 移动时间允许(s)
      goal_checker:
        plugin: "nav2_controller::SimpleGoalChecker" # 简单目标检查器
        xy_goal_tolerance: 0.25 # 目标位置容差(m)
        yaw_goal_tolerance: 0.25 # 目标朝向容差(rad)
        stateful: true # 是否为有状态检查器
      FollowPath:
        plugin: "dwb_core::DWBLocalPlanner" # DWB局部路径规划器，基于动态窗口法
        debug_trajectory_details: false # 是否启用轨迹调试细节
        min_vel_x: 0.0 # 最小线速度(m/s)
        max_vel_x: 0.7 # 最大线速度(m/s)
        min_vel_y: -0.2 # 最小侧向速度(m/s)
        max_vel_y: 0.2 # 最大侧向速度(m/s)
        max_vel_theta: 1.7 # 最大角速度(rad/s)
        min_speed_xy: 0.0 # 最小平移速度(m/s)
        max_speed_xy: 0.72 # 最大平移速度(m/s)
        min_speed_theta: 0.0 # 最小旋转速度(rad/s)
        acc_lim_x: 1.5 # 线加速度限制(m/s^2)
        acc_lim_y: 0.8 # 侧向加速度限制(m/s^2)
        acc_lim_theta: 2.5 # 角加速度限制(rad/s^2)
        decel_lim_x: -1.5 # 线减速度限制(m/s^2)
        decel_lim_y: -0.8 # 侧向减速度限制(m/s^2)
        decel_lim_theta: -2.5 # 角减速度限制(rad/s^2)
        vx_samples: 20 # 线速度采样点数
        vy_samples: 5 # 侧向速度采样点数
        vtheta_samples: 20 # 角速度采样点数
        sim_time: 1.7 # 轨迹模拟时间(s)
        trans_stoped_velocity: 0.1 # 判断平移是否停止的速度阈值(m/s)
        short_circuit_trajectory_evaluation: true # 是否启用轨迹评估短路，若某条规则较差则提前终止评估
        stateful: true # 是否为有状态规划器，保留上次计算状态，平滑控制
        linear_granularity: 0.05 # 线速度采样粒度(m/s)
        angular_granularity: 0.025 # 角速度采样粒度(rad/s)
        transform_tolerance: 0.2 # 坐标变换容差(s)，允许的TF延迟时间
        critics: # 局部路径评分器列表
          [
            "RotateToGoal", # 旋转到目标评分器
            "Oscillation", # 振荡评分器
            "BaseObstacle", # 基础障碍物评分器
            "GoalAlign", # 目标对齐评分器
            "PathAlign", # 路径对齐评分器
            "PathDist", # 路径距离评分器
            "GoalDist", # 目标距离评分器
          ]
        BaseObstacle.scale: 0.02 # 基础障碍物评分器权重
        PathAlign.scale: 20.0 # 路径对齐评分器权重
        PathDist.scale: 20.0 # 路径距离评分器权重
        GoalAlign.scale: 24.0 # 目标对齐评分器权重
        GoalDist.scale: 24.0 # 目标距离评分器权重
        RotateToGoal.scale: 32.0 # 旋转到目标评分器权重
        RotateToGoal.slowing_factor: 5.0 # 旋转到目标减速因子
        RotateToGoal.lookahead_time: -1.0 # 旋转到目标前瞻时间
        PathAlign.forward_point_distance: 0.1 # 路径对齐前瞻距离(m)，使用前方点计算路径对齐误差
        GoalAlign.forward_point_distance: 0.1 # 目标对齐前瞻距离(m)，使用前方点计算目标对齐误差
  ```

- 4 `smoother_server`节点：

  ```yaml
  smoother_server: # 路径平滑器参数
    ros__parameters:
      use_sim_time: false
      smoother_plugins: ["simple_smoother"] # 启用的路径平滑器插件列表
      simple_smoother: # 简单路径平滑器
        plugin: "nav2_smoother::SimpleSmoother" # 简单路径平滑器
        tolerance: 1.0e-10 # 平滑容差
        max_its: 1000 # 最大迭代次数
        do_refinement: true # 是否进行路径细化
  ```

- 5 `velocity_smoother`节点：

  ```yaml
  velocity_smoother: # 速度平滑器参数
    ros__parameters:
      use_sim_time: false
      smoothing_frequency: 20.0 # 平滑频率(Hz)
      scale_velocities: false # 是否缩放速度
      feedback: "OPEN_LOOP" # 速度反馈模式
      max_velocity: [0.6, 0.2, 1.7] # 最大速度[m/s, m/s, rad/s]
      min_velocity: [0.0, -0.2, -1.7] # 最小速度[m/s, m/s, rad/s]
      max_accel: [1.5, 0.8, 2.5] # 最大加速度[m/s^2, m/s^2, rad/s^2]
      max_decel: [-1.5, -0.8, -2.5] # 最大减速度[m/s^2, m/s^2, rad/s^2]
      odom_topic: /fastlio2/lio_odom # 里程计话题
  ```

- 6 `behavior_server`节点：

  ```yaml
  behavior_server: # 行为服务器参数
    ros__parameters:
      use_sim_time: false
      global_frame: map # 全局坐标系
      robot_base_frame: base_footprint # 机器人机体坐标系
      costmap_topic: local_costmap/costmap_raw # 代价地图话题
      footprint_topic: local_costmap/published_footprint # 机器人足迹话题
      behavior_plugins: ["spin", "backup", "drive_on_heading", "wait"] # 启用的行为插件列表
      spin:
        plugin: "nav2_behaviors/Spin" # 旋转行为插件
      backup:
        plugin: "nav2_behaviors/BackUp" # 后退行为插件
      drive_on_heading:
        plugin: "nav2_behaviors/DriveOnHeading" # 朝向行驶行为插件
      wait:
        plugin: "nav2_behaviors/Wait" # 等待行为插件
  ```

- 7 `waypoint_follower`节点：

  ```yaml
  waypoint_follower: # 路点跟随器参数
    ros__parameters:
      use_sim_time: false
      loop_rate: 20 # 循环频率(Hz)
      stop_on_failure: false # 路点跟随失败时是否停止
      waypoint_task_executor_plugin: "wait_at_waypoint" # 路点任务执行器插件
      wait_at_waypoint: # 路点等待插件
        plugin: "nav2_waypoint_follower::WaitAtWaypoint" # 路点等待插件
        enabled: true
        waypoint_pause_duration: 200 # 路点暂停时间(ms)
  ```

- 8 `map_server`节点：

  ```yaml
  map_server: # 地图服务器参数
    ros__parameters:
      use_sim_time: false
      yaml_filename: "" # 二维栅格化地图配置文件路径
  ```

- 9 `map_saver`节点：

  ```yaml
  map_saver: # 地图保存器参数
    ros__parameters:
      use_sim_time: false
      save_map_timeout: 5.0 # 地图保存超时时间(s)
      free_thresh_default: 0.25 # 默认空闲阈值
      occupied_thresh_default: 0.65 # 默认占用阈值
      map_subscribe_transient_local: true # 是否使用瞬态本地订阅地图
  ```

- 10 `local_costmap`节点：

  ```yaml
  local_costmap: # 局部代价地图参数
    local_costmap: # 局部代价地图配置
      ros__parameters:
        use_sim_time: false
        update_frequency: 10.0 # 更新频率(Hz)
        publish_frequency: 5.0 # 发布频率(Hz)
        global_frame: odom # 全局坐标系
        robot_base_frame: base_footprint # 机器人机体坐标系
        rolling_window: true # 是否启用滚动窗口
        width: 6 # 地图宽度(m)
        height: 6 # 地图高度(m)
        resolution: 0.05 # 地图分辨率(m/cell)
        robot_radius: 0.35 # 机器人半径(m)
        transform_tolerance: 0.2 # 坐标变换容差(s)
        plugins: ["voxel_layer", "inflation_layer"] # 启用的代价地图插件列表
        voxel_layer:
          plugin: "nav2_costmap_2d::VoxelLayer" # 体素层插件
          enabled: true # 是否启用
          publish_voxel_map: false # 是否发布体素地图
          origin_z: -0.5 # 地图原点Z轴位置(m)
          z_resolution: 0.05 # Z轴分辨率(m/voxel)
          z_voxels: 20 # Z轴体素数量
          max_obstacle_height: 2.0 # 最大障碍物高度(m)
          mark_threshold: 0 # 标记阈值
          observation_sources: pointcloud # 观测源列表
          pointcloud:
            topic: /fastlio2/body_cloud # 点云话题
            max_obstacle_height: 2.0 # 最大障碍物高度(m)
            min_obstacle_height: -0.2 # 最小障碍物高度(m)
            obstacle_max_range: 4.0 # 障碍物最大范围(m)
            obstacle_min_range: 0.2 # 障碍物最小范围(m)
            raytrace_max_range: 5.0 # 射线追踪最大范围(m), 就算超过距离没有激光点也不敢确认是否有障碍物
            raytrace_min_range: 0.2 # 射线追踪最小范围(m), 就算距离内没有激光点也不敢确认是否有障碍物
            clearing: true # 是否启用清除，启用后可以清除动态障碍物
            marking: true # 是否启用标记，启用后可以标记障碍物
            data_type: "PointCloud2" # 数据类型
        inflation_layer:
          plugin: "nav2_costmap_2d::InflationLayer" # 膨胀层插件
          inflation_radius: 0.5 # 膨胀半径(m)
          cost_scaling_factor: 3.0 # 代价缩放因子
  ```

- 11 `global_costmap`节点：

  ```yaml
  global_costmap: # 全局代价地图参数
    global_costmap: # 全局代价地图配置
      ros__parameters:
        use_sim_time: false
        update_frequency: 2.0 # 更新频率(Hz)
        publish_frequency: 1.0 # 发布频率(Hz)
        global_frame: map # 全局坐标系
        robot_base_frame: base_footprint # 机器人机体坐标系
        resolution: 0.02 # 地图分辨率(m/cell)
        robot_radius: 0.35 # 机器人半径(m)
        transform_tolerance: 0.2 # 坐标变换容差(s)
        plugins: ["static_layer", "inflation_layer"] # 启用的代价地图插件列表
        static_layer: # 静态层插件
          plugin: "nav2_costmap_2d::StaticLayer" # 静态层插件
          map_subscribe_transient_local: true # 是否使用瞬态本地订阅地图
        inflation_layer: # 膨胀层插件
          plugin: "nav2_costmap_2d::InflationLayer" # 膨胀层插件
          inflation_radius: 0.5 # 膨胀半径(m)
          cost_scaling_factor: 3.0 # 代价缩放因子
  ```

- 12 `lifecycle_manager_localization`节点：

  ```yaml
  lifecycle_manager_localization: # 生命周期定位管理器参数
    ros__parameters:
      use_sim_time: false
      autostart: true # 是否自动启动
      node_names: ["map_server"] # 管理的节点列表
  ```

- 13 `lifecycle_manager_navigation`节点：

  ```yaml
  lifecycle_manager_navigation: # 生命周期导航管理器参数
    ros__parameters:
      use_sim_time: false
      autostart: true
      node_names:
        - controller_server # 局部路径规划器
        - planner_server # 全局路径规划器
        - smoother_server # 路径平滑器
        - behavior_server # 行为服务器
        - bt_navigator # 行为树导航器
        - waypoint_follower # 路点跟随器
        - velocity_smoother # 速度平滑器
        - global_costmap # 全局代价地图
        - local_costmap # 局部代价地图
  ```

##### 7.4.4.3 编译并执行功能包

在终端中进入工作空间根目录，编译[go2_nav2](./src/map/go2_nav2/)功能包：

```bash
colcon build --packages-select go2_nav2
source ./install/setup.bash
```

执行[go2_nav2](./src/map/go2_nav2/)功能包：

```bash
ros2 launch go2_nav2 go2_nav2.launch.py
```

测试结果如下所示：

<p align="center" style="display:flex; justify-content:center; gap:12px;">
  <img src="./readme_image/32.gif" width="48%">
  <img src="./readme_image/33.gif" width="48%">
</p>

如果需要通过节点发送导航目标，可以先在执行上述功能包，导航至目标点后，执行如下指令获取目标点坐标：

```bash
ros2 run tf2_ros tf2_echo map base_footprint
```

例如输出为：

```text
At time 1768219281.29438734
- Translation: [4.711, 1.168, 0.500]
- Rotation: in Quaternion (xyzw) [0.006, -0.003, 0.205, 0.979]
- Rotation: in RPY (radian) [0.011, -0.008, 0.413]
- Rotation: in RPY (degree) [0.648, -0.477, 23.660]
- Matrix:
  0.916 -0.401 -0.003  4.711
  0.401  0.916 -0.014  1.168
  0.008  0.011  1.000  0.500
  0.000  0.000  0.000  1.000
```

此时，目标点坐标即为`x=4.711`、`y=1.168`、`yaw=0.413(rad)`。

#### 7.4.5 跨域导航通信

考虑到实际应用中，`fastlio2 + localizer`的`cpu`算法在高频率下运行会占用较多计算资源，影响`nav2`的实时性，因此可以将高层控制与数据采集部署在 Jetson Orin NX 等边缘计算设备上，而将`fastlio2 + localizer +nav2`部署在主机或服务器等高性能处理器上，通过`ROS2`的分布式通信功能实现跨域导航控制。

##### 7.4.5.1 跨域通信架构

在该通信架构中，Jetson Orin NX 端运行数据采集和运动控制功能包，采集`Livox MID360`点云及`IMU`数据，并通过`go2_twist_bridge`功能包将订阅的`/cmd_vel`话题转换为`unitree_api/msg/Request`消息发送给 Go2 机器人，实现运动控制，架构如下所示：

<p align="center">
   <img src="readme_image/34.png" alt="跨域通信架构" style="width: 80%">
</p>

##### 7.4.5.2 PC 端跨域通信配置

PC 与 Jetson Orin NX 通过`ROS2`的`CycloneDDS`通信协议进行数据交互，但由于之前在环境变量中配置`unitree_ros2`中的`setup.bash`文件，且强行绑定了`eno1`网卡进行通信，因此首先需要在`.bashrc`文件中注释掉之前添加的环境变量配置：

```bash
#source /home/wizard/unitree_ros2/setup.sh
```

根据上述通信架构，PC 端将在`domain=1`下运行定位和导航功能包，订阅 Jetson Orin NX 端在`domain=1`下发布的`/livox/lidar`及`/livox/imu`话题，并发布`/cmd_vel`话题至 Jetson Orin NX 端的`domain=1`下。因此需要将`cylconedds`配置在`domain=1`，且可多播通信的环境下运行。在`$HOME`目录下创建并编辑`dds_pc.sh`脚本文件：

```shell
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID=1
export CYCLONEDDS_URI="
<CycloneDDS>
  <Domain>
    <General>
      <AllowMulticast>true</AllowMulticast>
      <Interfaces>
        <NetworkInterface name=\"enp14s0\" priority=\"default\" multicast=\"true\"/>
      </Interfaces>
    </General>
    <Discovery>
      <Peers>
        <Peer address=\"192.168.3.139\"/>
      </Peers>
    </Discovery>
  </Domain>
</CycloneDDS>"
```

其中：

- `enp14s0`为 PC 端的网卡名称，需与 Jetson Orin NX 端的无线网卡处于同一网段；
- `192.168.3.139`为 Jetson Orin NX 端的无线网卡`ip`地址。

##### 7.4.5.3 Jetson Orin NX 端跨域通信配置

同理于 PC 端，需要在`.bashrc`文件中注释掉之前添加的环境变量配置：

```bash
#source /home/wizard/unitree_ros2/setup.sh
```

Jetson Orin NX 端将在`domain=1`下运行数据采集和运动控制功能包，发布`/livox/lidar`及`/livox/imu`话题，并订阅 PC 端在`domain=1`下发布的`/cmd_vel`话题。由于订阅的`/cmd_vel`话题处于`domain=1`下，因此需要一个中间桥接节点将`domain=1`下的`/cmd_vel`话题重新发布为`domain=0`下的`/cmd_vel`话题，并利用`go2_twist_bridge`功能包将该速度消息转换为`unitre_api/msg/Request`消息发送给 Go2。

因此需要配置三个环境变量脚本文件：
source ./dds_pc_wifi.sh
在`$HOME`目录下创建并编辑`dds_jetson_pc.sh`脚本文件：

```shell
#!/bin/bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID=1
export CYCLONEDDS_URI="
<CycloneDDS>
  <Domain>
    <General>
      <AllowMulticast>true</AllowMulticast>
      <Interfaces>
        <NetworkInterface name=\"lo\" priority=\"default\" multicast=\"false\"/>
        <NetworkInterface name=\"wlP1p1s0\" priority=\"default\" multicast=\"true\"/>
      </Interfaces>
    </General>

    <Discovery>
      <Peers>
        <Peer address=\"192.168.3.99\"/>
      </Peers>
    </Discovery>
  </Domain>
</CycloneDDS>"
```

其中：

- `wlP1p1s0`为 Jetson Orin NX 端的无线网卡名称，需与 PC 端的有线网卡处于同一网段；
- `lo`为本地回环网卡名称，用于节点间本地通信；
- `192.168.3.99`为 PC 端的网卡`ip`地址。

在`$HOME`目录下创建并编辑`dds_jetson_go2.sh`脚本文件：

```shell
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID=0
export CYCLONEDDS_URI="
<CycloneDDS>
  <Domain>
    <General>
      <AllowMulticast>true</AllowMulticast>
      <Interfaces>
        <NetworkInterface name=\"eno1\" priority=\"default\" multicast=\"true\"/>
      </Interfaces>
    </General>
  </Domain>
</CycloneDDS>"
```

其中，`eno1`为 Jetson Orin NX 端的有线网卡名称，用于与 Go2 机器人通信。

在`$HOME`目录下创建并编辑`dds_bridge.sh`脚本文件：

```shell
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI="
<CycloneDDS>
  <Domain>
    <General>
      <AllowMulticast>true</AllowMulticast>
      <Interfaces>
        <NetworkInterface name=\"eno1\" priority=\"default\" multicast=\"true\"/>
        <NetworkInterface name=\"wlP1p1s0\" priority=\"default\" multicast=\"true\"/>
      </Interfaces>
    </General>
  </Domain>
</CycloneDDS>"
```

其中：

- `eno1`为 Jetson Orin NX 端的有线网卡名称，用于与 Go2 机器人通信；
- `wlP1p1s0`为 Jetson Orin NX 端的无线网卡名称，用于与 PC 端通信。

同时配置一个桥接节点参数文件，在`$HOME`目录下创建并编辑`bridge_cmd_vel.yaml`文件：

```yaml
name: cmd_vel_bridge
from_domain: 1
to_domain: 0
topics:
  /cmd_vel:
    type: geometry_msgs/msg/Twist
```

##### 7.4.5.4 跨域导航通信测试

在 Jetson Orin NX 端，打开三个终端，分别执行如下指令：

终端 1(`domain=1`，执行`msg_MID360_launch.py`)：

```bash
source dds_jetson_pc.sh
ros2 launch livox_ros_driver2 msg_MID360_launch.py
```

终端 2(`CycloneDDS` 桥接节点，将`domain=1`下的`/cmd_vel`话题桥接到`domain=0`下)：

```bash
source ./dds_bridge.sh
ros2 run domain_bridge domain_bridge --from 1 --to 0 ./bridge_cmd_vel.yaml
```

终端 3(`domain=0`，执行`go2_twist_bridge`功能包)：

```bash
source ~/dds_jetson_go2.sh
ros2 launch go2_twist_bridge twist_bridge.launch.py
```

在 PC 端，打开一个终端，执行如下指令：

```bash
source ./dds_pc.sh
ros2 launch go2_nav2 nav2_on_pc.launch.py
```

在`rviz2`中查看定位效果并发布导航命令。

##### 7.4.5.5 CLI 重置方法实现跨设备通信

除了上述方法外，也可以通过每次 Jetson Orin NX 开机，重新配置`CLI`并识别 Go2 的方式实现跨设备通信。具体做法如下：

- 1. 在 Jetson Orin NX 和 PC 的`.bashrc`文件中注释掉之前添加的环境变量配置，并添加`RMW_IMPLEMENTATION`环境变量：

  ```bash
  #source /home/wizard/unitree_ros2/setup.sh
  export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
  ```

- 2. 在 Jetson Orin NX 每次开机后，打开终端，执行如下指令，重新配置`CLI`识别 Go2 机器人：

  ```bash
  source ~/unitree_ros2/setup.sh
  ros2 daemon stop
  ros2 daemon start
  ```

  此步骤是为了`CLI`能够正确识别并配置 Go2 机器人的网口，若不执行该步骤，可能会导致无法通过`ROS2`与 Go2 机器人通信，且无法订阅和发布 Go2 相关话题。也可以直接写成一个脚本文件`refresh_daemon.sh`，每次开机后执行该脚本文件即可。

此时关闭终端，便可正常运行功能包，此时`CLI`已正确识别 Go2，且`CycloneDDS`没有强绑定网卡，可以实现跨设备通信。

此时在 PC 中实现导航与定位的方式为：

- 1. Jetson Orin NX 端运行数据采集、运动控制及 Go2 状态发布功能包，即：作为上位机 PC 与 Go2 及传感器间的数据交换桥梁，不参与算法。在终端中执行如下指令：

  ```bash
  ros2 launch go2_driver driver_on_jetson.launch.py
  ```

- 2. 在 PC 端运行定位与导航功能包。在终端中执行如下指令：

  ```bash
  ros2 launch go2_nav2 nav2_on_pc.launch.py
  ```

## 第八章 本地部署大语言模型及 ASR 服务

### 8.1 本地部署 LLM 服务

在本项目中，使用`llama.cpp`部署本地大语言模型服务，实现离线文本生成与对话功能。以下为部署步骤：

#### 8.1.1 llama.cpp 编译与安装

```bash
sudo apt update
sudo apt install -y git cmake build-essential ninja-build pkg-config python3 python3-pip curl
sudo apt install -y ccache
git clone https://github.com/ggml-org/llama.cpp
cd llama.cpp
git submodule update --init --recursive
cmake -S . -B build -G Ninja -DGGML_CUDA=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=87
cmake --build build -j$(nproc)
```

生成的`server`一般在：

```bash
ls -lh build/bin/llama-server
```

#### 8.1.2 本地部署权重模型

使用`huggingface hub`工具下载`DeepSeek-R1-Distill-Qwen-7B-GGUF`模型权重。

安装`huggingface hub`工具：

```bash
pip install -U "huggingface_hub[cli]"
```

下载模型权重：

```bash
mkdir -p ~/llm_gguf
cd ~/llm_gguf
hf download bartowski/DeepSeek-R1-Distill-Qwen-7B-GGUF --include "DeepSeek-R1-Distill-Qwen-7B-Q4_K_M.gguf" --local-dir ./
```

#### 8.1.3 本地 LLM 服务测试

启动`llama.cpp`并指定`DeepSeek-R1-Distill-Qwen-7B-Q4_K_M.gguf`模型权重：

```bash
~/Code/llama.cpp/build/bin/llama-server   -m ~/llm_gguf/DeepSeek-R1-Distill-Qwen-7B-Q4_K_M.gguf   --host 127.0.0.1 --port 8080   --ctx-size 2048   --n-gpu-layers 999
```

对话服务测试：

```bash
curl http://127.0.0.1:8080/v1/chat/completions \
  -H "Content-Type: application/json" \
  -d '{
    "model":"local",
    "messages":[{"role":"user","content":"你好"}],
    "temperature":0.7
  }'
```

测试结果：

```bash
wizard@wizard-Ubuntu-22:~$ curl http://127.0.0.1:8080/v1/chat/completions \
  -H "Content-Type: application/json" \
  -d '{
    "model":"local",
    "messages":[{"role":"user","content":"你好"}],
    "temperature":0.7
  }'
{"choices":[{"finish_reason":"stop","index":0,"message":{"role":"assistant","content":"你好！很高兴见到你，有什么我可以帮忙的吗？"}}],"created":1767882509,"model":"DeepSeek-R1-Distill-Qwen-7B-Q4_K_M.gguf","system_fingerprint":"b7636-f47edb8c1","object":"chat.completion","usage":{"completion_tokens":17,"prompt_tokens":4,"total_tokens":21},"id":"chatcmpl-W7QWNU3pppxrYJEbtCVT29I9Scf3ZLt4","timings":{"cache_n":0,"prompt_n":4,"prompt_ms":17.354,"prompt_per_token_ms":4.3385,"prompt_per_second":230.49441051054512,"predicted_n":17,"predicted_ms":120.216,"predicted_per_token_ms":7.071529411764706,"predicted_per_second":141.41212484195114}}
```

### 8.2 提示词工程

在本项目中，设计了一套适用于 Go2 导航与机械臂动作的提示词工程，提升大语言模型在机器人交互中的表现。以下为提示词设计示例：

```python
def build_prompt(user_text: str) -> str:
    schema = r'{"action":"fetch|go|inspect|place|chat","first_place_query":"string","second_place_query":"string","object_query":"string"}'
    return (
        "你是机器人任务语义解析器，只输出一行严格JSON，不要<think>，不要解释，不要额外键。\n"
        f"输出格式必须完全一致：{schema}\n"
        "动作定义：\n"
        "- fetch：去某地拿/取/抓/带回某物\n"
        "- go：仅移动到地点\n"
        "- inspect：去某地查看/检查/找一下（面向场景或物体）\n"
        "- place：把某物放到某地\n"
        "- chat：非机器人动作请求（闲聊/问答/时间/天气/解释/计算/知识问答/系统状态等），此时三个字段必须都为空字符串。\n"
        "\n"
        "地点抽取规则：\n"
        "- first_place_query：一级地点（房间/区域），如：客厅/餐厅/厨房/卧室/走廊/书房/玄关。\n"
        "- second_place_query：二级地点名词（必须是“承载物/家具/台面/放置点/区域”，不是目标物体），如：桌子/餐桌/茶几/书桌/书架/柜子/抽屉/床/沙发/门口。\n"
        "  - 严格限制：second_place_query 只能是固定环境中的家具/承载物/台面/区域；绝对禁止填入可被拿取的目标物体（如：杯子/雨伞/本子/笔/钥匙/手机/充电器/衣服）。\n"
        "  - 如果句子中没有出现明确的承载物/家具/台面（例如只有“去书房拿本子/拿笔”），则 second_place_query 必须输出空字符串 \"\"。\n"
        "  - second_place_query 必须去掉方位词：上/下/左/右/前/后/里/外/旁边/附近/上面/下面/前面/后面/左边/右边。\n"
        "  - 例如“客厅的桌子上”应输出 first_place_query=客厅，second_place_query=桌子（不要‘上’）。\n"
        "\n"
        "object_query 抽取规则（非常重要，必须严格遵守）：\n"
        "- object_query 只能包含【视觉/几何可直接判别】的修饰词 + 物体名词本体。\n"
        "- 必须删除任何【非视觉可判别】以及数量的修饰或前缀，它们绝对禁止出现在 object_query 中，包括但不限于：\n"
        "  - 所有权/指代：我的、你/你的、他/他的、她/她的、它/它的、别人/别人的、自己的\n"
        "  - 指示代词：这个、那个、这些、那些\n"
        "  - 主观/偏好/关系：我最喜欢的、常用的、重要的、给我的、帮我的\n"
        "  - 时间/状态：刚才的、之前的、新的、旧的\n"
        "- 必须保留（如果出现）：\n"
        "  - 颜色：红色、蓝色、透明、白色、黑色（必须严格遵守，只能是颜色，不能是其他描述词，一定要删除上述的数量和非视觉判别词）\n"
        "  - 形状：圆形、方形、长条形（必须严格遵守，只能是形状，不能是其他描述词，一定要删除上述的数量和非视觉判别词）\n"
        "  - 大小/程度：大、小、最大的、最小的（必须严格遵守，只能是程度，不能是其他描述词，一定要删除上述的数量和非视觉判别词）\n"
        "- 关于“的”的处理：\n"
        "  - 颜色/形状类可以去掉“的”（例如：红色的杯子 -> 红色杯子，圆形的盘子 -> 圆形盘子）。\n"
        "  - 程度/最值类必须保留“的”，不要删除（例如：最大的本子、最小的杯子、更大的盒子、比较大的箱子 都必须原样保留）。\n"
        "\n"
        "强制规则（非常重要）：\n"
        "- 如果用户不要求机器人移动/抓取/放置/检查场景，而是在问时间、天气、知识、解释、计算、闲聊，必须 action=chat，且 first_place_query/second_place_query/object_query 全部输出 \"\"。\n"
        "\n"
        "示例：\n"
        "用户：现在是几点钟\n"
        "JSON：{\"action\":\"chat\",\"first_place_query\":\"\",\"second_place_query\":\"\",\"object_query\":\"\"}\n"
        "用户：去客厅拿我的雨伞\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"客厅\",\"second_place_query\":\"\",\"object_query\":\"雨伞\"}\n"
        "用户：去客厅的桌子上拿一个红色的杯子\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"客厅\",\"second_place_query\":\"桌子\",\"object_query\":\"一个红色杯子\"}\n"
        "用户：去客厅的桌子上拿我最喜欢的那个透明杯子\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"客厅\",\"second_place_query\":\"桌子\",\"object_query\":\"透明杯子\"}\n"
        "用户：去我的书房的电脑桌上取我的黑色签字笔\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"书房\",\"second_place_query\":\"电脑桌\",\"object_query\":\"黑色签字笔\"}\n"
        "用户：去我的书房拿他的最大的本子\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"书房\",\"second_place_query\":\"\",\"object_query\":\"最大的本子\"}\n"
        "用户：去客厅\n"
        "JSON：{\"action\":\"go\",\"first_place_query\":\"客厅\",\"second_place_query\":\"\",\"object_query\":\"\"}\n"
        f"用户：{user_text}\n"
        "JSON："
    )
```

通过配置提示词，从而做到语义解析，并输出严格的结构化指令，供机器人后续任务规划与执行使用。

测试脚本见[interactivate_llama_parse.py](./python_tools/interactivate_llama_parse.py)。

其中，`temperature`表示生成文本的随机程度，范围为`0.0`到`1.0`，数值越低表示生成的文本越确定且一致，数值越高表示生成的文本越随机且具创造性。在本项目中，此处设置为`0.0`，以确保输出的稳定性、一致性及可复现性。

## 第九章 双目相机

### 9.1 Realsense D435i 相机

在本项目中，使用 Intel Realsense D435i 双目相机采集 RGB-D 图像用于`VLM`环境感知。D435i 相机配置于机械臂末端。

#### 9.1.1 Realsense SDK 安装

##### 9.1.1.1 Linux 安装

使用源码编译的方式安装 Realsense SDK：

```bash
git clone https://github.com/realsenseai/librealsense.git
cd librealsense
mkdir build && cd build
cmake ..
cmake --build .
sudo make install
```

使用`realsense-viewer`工具测试相机是否安装成功：

```bash
realsense-viewer
```

##### 9.1.1.2 Jetson 安装

区别于 PC，使用`RSUSB`后端源码编译的方式安装 Realsense SDK：

```bash
git clone https://github.com/realsenseai/librealsense.git
cd librealsense
mkdir build
sudo bash ./scripts/libuvc_installation.sh
```

使用`realsense-viewer`工具测试相机是否安装成功：

```bash
realsense-viewer
```

#### 9.1.2 Realsense ROS2 驱动安装

安装依赖：

```bash
mkdir -p ~/Code/realsense/src && cd ~/Code/realsense/src
git clone https://github.com/IntelRealSense/realsense-ros.git -b ros2-master
cd ../
sudo apt-get install python3-rosdep -y
sudo rosdep init
rosdep update
rosdep install -i --from-path src --rosdistro $ROS_DISTRO --skip-keys=librealsense2 -y
```

使用源码编译的方式安装 Realsense ROS2 驱动：

```bash
cd ~/Code/realsense/
cd realsense-ros
colcon build
source ./install/setup.bash
```

#### 9.1.3 Realsense D435i ROS2 驱动配置

`rs_camera_launch.py` 启动配置文件字段说明：

|                      配置字段                      | 描述                                                                               |
| :------------------------------------------------: | ---------------------------------------------------------------------------------- |
|                   `camera_name`                    | 相机节点名称                                                                       |
|                 `camera_namespace`                 | 相机命名空间                                                                       |
|                    `serial_no`                     | 相机序列号                                                                         |
|                   `usb_port_id`                    | 相机 USB 端口 ID                                                                   |
|                   `device_type`                    | 设备类型                                                                           |
|                   `config_file`                    | 配置文件路径                                                                       |
|                  `json_file_path`                  | 加载`Advanced Mode`JSON 配置                                                       |
|                  `initial_reset`                   | 启动时重置相机，防止相机数据流被占用                                               |
|             `accelerate_gpu_with_glsl`             | 使用`OpenGL/GLSL`加速(一般不开)                                                    |
|                 `rosbag_filename`                  | 用`.bag`文件作为“虚拟设备”回放                                                     |
|                   `rosbag_loop`                    | 回放`bag`时循环播放                                                                |
|                    `log_level`                     | 驱动日志级别                                                                       |
|                   `enable_color`                   | 启用彩色数据流                                                                     |
|             `rgb_camera.color_profile`             | 彩色数据流配置: `宽x高xFPS`(`0,0,0`: 自动)                                         |
|             `rgb_camera.color_format`              | 彩色像素格式(常用`RGB8`)                                                           |
|         `rgb_camera.enable_auto_exposure`          | 启用彩色模块自动曝光                                                               |
|                   `enable_depth`                   | 启用深度数据流                                                                     |
|                   `enable_infra`                   | 启用红外数据流，常用于低光环境，但是一般不用(D435i 搭载了红外传感器)               |
|                  `enable_infra1`                   | 启用左眼红外数据流(D435i 搭载了左红外传感器)                                       |
|                  `enable_infra2`                   | 启用右眼红外数据流(D435i 搭载了右红外传感器)                                       |
|            `depth_module.depth_profile`            | 深度数据流配置: `宽x高xFPS`(`0,0,0`: 自动)                                         |
|            `depth_module.depth_format`             | 深度像素格式(常用`Z16`)                                                            |
|            `depth_module.infra_profile`            | 红外数据流配置: `宽x高xFPS`(`0,0,0`: 自动)                                         |
|            `depth_module.infra_format`             | 红外像素格式                                                                       |
|            `depth_module.infra1_format`            | 左眼红外像素格式                                                                   |
|            `depth_module.infra2_format`            | 右眼红外像素格式                                                                   |
|            `depth_module.color_profile`            | D405 彩色数据流配置                                                                |
|            `depth_module.color_format`             | D405 彩色像素格式                                                                  |
|              `depth_module.exposure`               | 深度曝光值                                                                         |
|                `depth_module.gain`                 | 手动深度增益                                                                       |
|             `depth_module.hdr_enabled`             | `HDR`模式                                                                          |
|        `depth_module.enable_auto_exposure`         | 启用深度模块自动曝光                                                               |
|             `depth_module.exposure.1`              | `HDR`模式第一组曝光                                                                |
|               `depth_module.gain.1`                | `HDR`模式第一组曝光增益                                                            |
|             `depth_module.exposure.2`              | `HDR`模式第二组曝光                                                                |
|               `depth_module.gain.2`                | `HDR`模式第二组曝光增益                                                            |
|                   `enable_sync`                    | 设备内部视频流同步(使`depth/color/infra`更同帧)                                    |
|         `depth_module.inter_cam_sync_mode`         | 多相机硬件同步模式                                                                 |
|                   `enable_rgbd`                    | 发布`RGBD`组合数据流话题                                                           |
|                   `enable_gyro`                    | 启用陀螺仪数据流                                                                   |
|                   `enable_accel`                   | 启用加速度计数据流                                                                 |
|                     `gyro_fps`                     | 陀螺仪数据流帧率(`0`: 自动)                                                        |
|                  `enable_motion`                   | DDS 设备`motion`数据流(D435i 通常不开启)                                           |
|                    `accel_fps`                     | 加速度计帧率(`0`: 自动)                                                            |
|                 `unite_imu_method`                 | 启用陀螺仪、加速度计融合对齐(`0`: 不融合; `1`： 简单时间戳拷贝; `2`: 线性插值对齐) |
|                  `clip_distance`                   | 裁剪距离                                                                           |
|               `angular_velocity_cov`               | IMU 角速度协方差                                                                   |
|                 `linear_accel_cov`                 | IMU 线性加速度协方差                                                               |
|                `diagnostics_period`                | 诊断数据发布频率(`0`: 不发布)                                                      |
|                    `publish_tf`                    | 启用相机 TF 发布                                                                   |
|                 `tf_publish_rate`                  | TF 发布频率                                                                        |
|                  `base_frame_id`                   | 相机 TF 基坐标系                                                                   |
|                    `tf_prefix`                     | 多相机 TF 前缀                                                                     |
|                `pointcloud.enable`                 | 启用 RGB 点云发布                                                                  |
|             `pointcloud.stream_filter`             | 点云纹理数据流来源(`2`: 彩色数据)                                                  |
|          `pointcloud.stream_index_filter`          | 纹理数据流索引                                                                     |
|              `pointcloud.ordered_pc`               | 启用有序点云发布(保持与图像像素一一对应)                                           |
|        `pointcloud.allow_no_texture_points`        | 允许无纹理点输出                                                                   |
|                `align_depth.enable`                | 对齐深度到彩色坐标                                                                 |
|                 `colorizer.enable`                 | 启用深度伪彩                                                                       |
|             `decimation_filter.enable`             | 启用降采样(降低负载)                                                               |
|        `decimation_filter.filter_magnitude`        | 降采样强度(`2`: 一半)                                                              |
|              `rotation_filter.enable`              | 启用图像旋转                                                                       |
|             `rotation_filter.rotation`             | 图像旋转角度                                                                       |
|              `spatial_filter.enable`               | 启用空间滤波器(平滑噪声，建议开启)                                                 |
|              `temporal_filter.enable`              | 启用时间滤波器(减少闪烁，动态场景慎用)                                             |
|             `disparity_filter.enable`              | 启用视差域滤波器                                                                   |
|            `hole_filling_filter.enable`            | 空洞填充(填补深度空洞，可能引入虚假深度)                                           |
|                 `hdr_merge.enable`                 | HDR 合成滤波                                                                       |
|             `wait_for_device_timeout`              | 设备等待超时(`-1`: 一直等待)                                                       |
|                `reconnect_timeout`                 | 断线重连超时                                                                       |
|                  `enable_safety`                   | 启用`safty stream`                                                                 |
|            `safety_camera.safety_mode`             | 启用安全相机模式                                                                   |
|            `enable_labeled_point_cloud`            | 启用带标签点云数据流                                                               |
| `depth_mapping_camera.labeled_point_cloud_profile` | 带标签点云数据流配置                                                               |
|                 `enable_occupancy`                 | 启用占用网格数据流(通常不开启)                                                     |
|      `depth_mapping_camera.occupancy_profile`      | 占用网格数据流配置                                                                 |

注意，Jetson 平台下部分参数名称略有不同：

|        Linux        |           Jetson           |
| :-----------------: | :------------------------: |
| `pointcloud.enable` | `pointcloud__neon_.enable` |

#### 9.1.4 创建 Realsense D435i ROS2 驱动测试功能包

在工作空间[camera](./src/camera/)目录下创建[realsense_driver](./src/camera/realsense_driver/)功能包：

```bash
ros2 pkg create realsense_driver --build-type ament_cmake --dependencies rclcpp
```

在[realsense_driver](./src/camera/realsense_driver/)功能包目录下创建[launch](./src/camera/realsense_driver/launch/)文件夹，并在该文件夹下创建[realsense_driver.launch.py](./src/camera/realsense_driver/launch/realsense_driver.launch.py)启动文件。

在[realsense_driver](./src/camera/realsense_driver/)功能包目录下创建[rviz](./src/camera/realsense_driver/rviz/)文件夹，并在该文件夹下创建[display.rviz](./src/camera/realsense_driver/rviz/display.rviz)可视化配置文件，内容可参考在`realsense/src/realsense_ros/realsense2_camera/launch/`目录下的`default.rviz`文件。

在[realsense_driver](./src/camera/realsense_driver/)功能包目录下创建[config](./src/camera/realsense_driver/config/)文件夹，并在该文件夹下创建[D435i_config.yaml](./src/camera/realsense_driver/config/D435i_config.yaml)驱动配置文件，配置参数参考[9.1.3 Realsense D435i ROS2 驱动配置](#913-realsense-d435i-ros2-驱动配置)。

#### 9.1.5 Realsense D435i ROS2 驱动测试

启动[realsense_driver](./src/camera/realsense_driver/)功能包：

```bash
ros2 launch realsense_driver realsense_driver.launch.py
```

测试结果如下所示：

<p align="center">
   <img src="./readme_image/35.png" alt="realsense驱动测试" style="width: 80%">
</p>

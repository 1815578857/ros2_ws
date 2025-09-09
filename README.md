# ROS2机器人仿真项目

这是一个基于ROS2的机器人仿真项目，包含多个功能包。

## 项目结构

```
ros2_ws_project_20250909_090524/
├── src/                    # 源代码目录
│   ├── cv/                 # OpenCV图像处理包
│   ├── ssr/                # Python机器人控制包
│   ├── ssr_cpp/            # C++机器人控制包
│   └── wpr_simulation2/    # 机器人仿真包
├── build/                  # 构建目录
├── install/                # 安装目录
├── PROJECT_INFO.txt        # 项目信息
├── DEPENDENCIES.txt        # 依赖清单
└── README.md              # 本文件
```

## 快速开始

1. **环境准备**
   ```bash
   # 安装ROS2 (如果未安装)
   sudo apt update
   sudo apt install ros-humble-desktop
   
   # 安装依赖
   sudo apt install ros-humble-gazebo-ros-pkgs
   sudo apt install ros-humble-cv-bridge
   sudo apt install libopencv-dev
   ```

2. **编译项目**
   ```bash
   cd ros2_ws_project_20250909_090524
   colcon build
   ```

3. **设置环境**
   ```bash
   source install/setup.bash
   ```

4. **运行仿真**
   ```bash
   # 启动单面仿真环境
   ros2 launch wpr_simulation2 wpr1_single_face.launch
   ```

## 功能包说明

- **cv**: 基于OpenCV的图像处理功能
- **ssr**: Python实现的机器人控制逻辑
- **ssr_cpp**: C++实现的机器人控制算法
- **wpr_simulation2**: 完整的机器人仿真环境

## 注意事项

- 确保系统已安装ROS2 Humble
- 需要Gazebo仿真环境支持
- 某些功能需要OpenCV库支持

## 技术支持

如有问题，请查看各包的package.xml文件了解详细依赖。

# CV 图像处理包

这是一个ROS2图像处理包，用于从仿真环境中获取相机视频流并进行图像处理，包括人脸检测功能。

## 功能

- **基础图像显示**：订阅相机话题并显示视频流
- **人脸检测**：使用OpenCV Haar分类器检测人脸
- **键盘控制**：支持键盘控制机器人移动

## 启动方法

### 方法一：小球检测环境

#### 第一步：启动带小球的仿真环境
```bash
cd /home/hello/ros2_ws
source install/setup.bash
ros2 launch wpr_simulation2 wpb_balls.launch.py
```

#### 第二步：启动小球随机移动（可选）
```bash
cd /home/hello/ros2_ws
source install/setup.bash
ros2 run wpr_simulation2 ball_random_move
```

#### 第三步：启动键盘控制（可选）
```bash
cd /home/hello/ros2_ws
source install/setup.bash
ros2 run wpr_simulation2 keyboard_vel_cmd
```

#### 第四步：启动CV节点
```bash
cd /home/hello/ros2_ws
source install/setup.bash
ros2 run cv cv_node
```

### 方法二：人脸检测环境

#### 第一步：启动包含人脸的仿真环境
```bash
cd /home/hello/ros2_ws
source install/setup.bash
ros2 launch wpr_simulation2 wpb_face.launch.py
```

#### 第二步：启动键盘控制（可选）
```bash
cd /home/hello/ros2_ws
source install/setup.bash
ros2 run wpr_simulation2 keyboard_vel_cmd
```

#### 第三步：启动人脸检测节点
```bash
cd /home/hello/ros2_ws
source install/setup.bash
ros2 run cv face_detection_node
```

## 键盘控制说明

键盘控制节点支持以下按键：
- **W** - 前进
- **S** - 后退  
- **A** - 左转
- **D** - 右转
- **空格** - 停止
- **Q** - 退出

## 节点说明

### cv_node
- **功能**：基础图像显示节点
- **订阅话题**：`/kinect2/qhd/image_raw`
- **功能**：显示相机拍摄的实时视频流

### face_detection_node
- **功能**：人脸检测节点
- **订阅话题**：`/kinect2/qhd/image_raw`
- **功能**：检测人脸并在检测到的人脸周围画紫色矩形框
- **日志输出**：每30帧输出一次检测信息（减少刷屏）

## 查看图像的方法

### 如果OpenCV窗口无法显示

#### 方法1：使用rqt图像查看器
```bash
ros2 run rqt_image_view rqt_image_view /kinect2/qhd/image_raw
```

#### 方法2：启动rqt图形界面
```bash
rqt
```
然后在rqt中选择：`Plugins` → `Visualization` → `Image View`，选择话题 `/kinect2/qhd/image_raw`

## 话题说明

### 订阅的话题
- `/kinect2/qhd/image_raw` - Kinect2相机的原始图像数据

### 发布的话题
- `/cv_display_image` - 处理后的图像数据（当无法显示OpenCV窗口时）

## 编译

```bash
cd /home/hello/ros2_ws
colcon build --packages-select cv
source install/setup.bash
```

## 故障排除

### 问题1：无法显示OpenCV窗口
**现象**：控制台显示"无法创建OpenCV窗口"警告
**解决**：使用rqt_image_view查看图像

### 问题2：没有图像数据
**现象**：没有看到图像处理日志
**解决**：检查仿真环境是否正常启动，确认相机话题存在

### 问题3：人脸检测刷屏
**现象**：控制台一直显示"检测到人脸"
**解决**：已修复，现在每30帧才输出一次检测信息

## 使用建议

1. **测试基础功能**：先运行cv_node测试图像显示
2. **测试人脸检测**：运行face_detection_node测试人脸检测
3. **使用键盘控制**：通过键盘控制机器人移动来测试不同角度的人脸检测
4. **查看检测结果**：如果OpenCV窗口无法显示，使用rqt查看图像
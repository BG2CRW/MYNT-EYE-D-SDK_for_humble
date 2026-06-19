# MYNT EYE D — ROS2 Humble 驱动

**中文** | [English](README.md)

适用于 **Ubuntu 22.04** 的 MYNT EYE D 深度相机 **ROS2 Humble** 驱动。由官方 ROS1 (Melodic) wrapper 移植，并针对 Linux 6.x 与多 USB 摄像头环境做了稳定性修复。

**测试平台**：Ubuntu 22.04 · ROS2 Humble · Kernel 6.8 · MYNT-EYE-D1000

## 功能

| 功能 | 状态 |
|------|------|
| 左/右目彩色与灰度图 | ✅ |
| 深度图 + 彩色点云 | ✅ |
| IMU (~200 Hz) | ✅ |
| 左右目 + 深度同时输出 (L+R+D) | ✅ |
| RViz2 可视化 | ✅ |
| 深度不可用时自动回退 color-only | ✅ |

## 仓库结构

```
MYNT-EYE-D-SDK/
├── src/mynteyed/          # SDK 源码
├── wrappers/ros2/         # ROS2 驱动包 mynteye_wrapper_d
├── wrappers/ros/          # 原 ROS1 wrapper（Melodic）
└── scripts/               # 辅助脚本
```

---

## 安装步骤

### 步骤 1 — 系统要求

| 项目 | 要求 |
|------|------|
| 操作系统 | Ubuntu 22.04 (Jammy) |
| ROS | ROS 2 Humble |
| 相机 | MYNT-EYE-D1000 或其它 D 系列（USB 3.0） |
| 连接 | USB 3.0 接口（深度流必需） |

### 步骤 2 — 安装 ROS 2 Humble

```bash
sudo apt update
sudo apt install -y \
  ros-humble-desktop \
  ros-humble-cv-bridge \
  ros-humble-image-transport \
  ros-humble-tf2-ros \
  ros-humble-rviz2 \
  python3-colcon-common-extensions

source /opt/ros/humble/setup.bash
```

若希望每个新终端自动加载 ROS 2，在 `~/.bashrc` 末尾加入：

```bash
source /opt/ros/humble/setup.bash
```

### 步骤 3 — 克隆仓库

```bash
git clone <repository-url> MYNT-EYE-D-SDK
cd MYNT-EYE-D-SDK
```

将 `<repository-url>` 替换为你的 Git 远程地址。

### 步骤 4 — 安装编译依赖

```bash
sudo apt install -y \
  build-essential \
  cmake \
  git \
  libopencv-dev \
  libv4l-dev \
  libjpeg-dev \
  libgtk-3-dev \
  libusb-dev \
  v4l-utils
```

### 步骤 5 — 配置 USB 权限

```bash
sudo cp scripts/config/mynteye-d1000.rules \
  /etc/udev/rules.d/mynteye-d1000.rules

sudo udevadm control --reload-rules
sudo udevadm trigger
```

**执行后请重新插拔相机。**

确认设备已识别：

```bash
lsusb | grep -E '0483:5720|1e4e:0120'
v4l2-ctl --list-devices
```

### 步骤 6 — 编译 SDK 与 ROS2 驱动

若使用 Conda，编译前先退出：

```bash
conda deactivate   # 未使用 Conda 可跳过
```

在 SDK 根目录执行：

```bash
make init    # 首次：安装额外依赖并检查权限
make ros2    # SDK → _install/ ；ROS2 → wrappers/ros2/install/
```

等价分步编译：

```bash
make init
make build
make install_local
./wrappers/ros2/build.sh
```

编译产物：

```
_install/                    # SDK 库
wrappers/ros2/install/       # ROS2 工作空间
```

### 步骤 7 — 验证深度流（建议）

深度流要求相机位于 `/dev/video0`–`/dev/video3`。请先拔掉其它 USB 摄像头，再重新插入 MYNT。

```bash
./scripts/check_mynt_depth.sh
```

正常输出应包含 `Open device success` 及类似 `1280x720` 的深度分辨率。

若深度失败且 video 序号较高：

```bash
./scripts/patch_espdi_video_scan.sh
./scripts/check_mynt_depth.sh
```

### 步骤 8 — 加载 ROS2 环境

**每次新开终端**、运行 `ros2` 前执行。会加载 ROS 2 Humble 与本地工作空间，并过滤 Conda / Isaac Sim 污染的 `LD_LIBRARY_PATH`：

```bash
source wrappers/ros2/ros2_env.sh
```

可选别名：

```bash
alias mynteye_env='source /path/to/MYNT-EYE-D-SDK/wrappers/ros2/ros2_env.sh'
```

---

## 运行驱动

### 启动节点

```bash
./scripts/stop_mynteye.sh
source wrappers/ros2/ros2_env.sh

ros2 launch mynteye_wrapper_d mynteye.launch.py
```

### RViz 可视化（另开终端）

```bash
source wrappers/ros2/ros2_env.sh
ros2 launch mynteye_wrapper_d display.launch.py
```

### 验证数据

```bash
source wrappers/ros2/ros2_env.sh

ros2 topic list | grep mynteye
ros2 topic hz /mynteye/left/image_color
ros2 topic hz /mynteye/depth/image_raw
ros2 topic hz /mynteye/imu/data_raw
```

典型频率：彩色 ~30 Hz，深度 ~5–6 Hz，IMU ~200 Hz。

---

## 常用启动模式

### 左眼 + 深度 + 点云（默认）

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py \
  dev_mode:=2 stream_mode:=2 framerate:=30
```

### 左右目 + 深度 + 点云（L+R+D）

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py \
  dev_mode:=2 stream_mode:=3 framerate:=30
```

### 仅彩色

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py dev_mode:=0
```

### 1280×480 左右目 + 深度

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py \
  dev_mode:=2 stream_mode:=1 framerate:=30
```

---

## ROS 话题

| 话题 | 类型 | 说明 |
|------|------|------|
| `/mynteye/left/image_color` | `sensor_msgs/Image` + `CameraInfo` | 左目彩色 |
| `/mynteye/right/image_color` | `sensor_msgs/Image` + `CameraInfo` | 右目彩色（`stream_mode=3` 或 `1`） |
| `/mynteye/left/image_mono` | `sensor_msgs/Image` | 左目灰度 |
| `/mynteye/right/image_mono` | `sensor_msgs/Image` | 右目灰度 |
| `/mynteye/depth/image_raw` | `sensor_msgs/Image` + `CameraInfo` | 16-bit 深度（mm） |
| `/mynteye/points/data_raw` | `sensor_msgs/PointCloud2` | 彩色点云 |
| `/mynteye/imu/data_raw` | `sensor_msgs/Imu` | IMU 原始数据 |
| `/mynteye/imu/data_raw_processed` | `sensor_msgs/Imu` | IMU 校正数据 |
| `/mynteye/temp/data_raw` | `mynteye_wrapper_d/Temp` | 传感器温度 |

### TF 坐标系

| 帧 ID | 说明 |
|-------|------|
| `mynteye_link_frame` | 相机基座 |
| `mynteye_left_color_frame` | 左目光学系 |
| `mynteye_right_color_frame` | 右目光学系 |
| `mynteye_depth_frame` | 深度光学系 |
| `mynteye_imu_frame` | IMU |

---

## 参数说明

Launch：`wrappers/ros2/src/mynteye_wrapper_d/launch/mynteye.launch.py`  
默认值：`wrappers/ros2/src/mynteye_wrapper_d/config/mynteye.yaml`

| 参数 | 默认 | 说明 |
|------|------|------|
| `dev_index` | `0` | 设备序号 |
| `dev_mode` | `2` | `0` 仅彩色 · `1` 仅深度 · `2` 彩色+深度 |
| `stream_mode` | `2` | 见下表 |
| `framerate` | `30` | 帧率；`stream_mode=3` 时建议 30 |
| `color_mode` | `0` | `0` raw · `1` rectified |
| `depth_mode` | `0` | `0` raw（点云必需）· `1` 伪彩 |
| `depth_type` | `0` | 深度图编码 |
| `color_stream_format` | `1` | `0` MJPG · `1` YUYV |
| `depth_stream_format` | `1` | 须为 YUYV |
| `ir_intensity` | `4` | IR 强度 0–10 |
| `ir_depth_only` | `false` | `true` 时 IR 图案不出现在彩色图 |
| `points_frequency` | `10` | 点云发布频率 (Hz) |
| `points_factor` | `1000.0` | 深度 mm→m 换算 |
| `enable_imu_on_start` | `true` | 启动即发布 IMU |
| `enable_depth_on_start` | `true` | 启动即发布深度/点云 |
| `imu_timestamp_align` | `true` | IMU 时间戳对齐 |

### stream_mode 对照

| 值 | 分辨率 | 左右目 | 深度 | 典型 fps |
|----|--------|--------|------|----------|
| 0 | 640×480 | 左 | 640×480 | 30/60 |
| 1 | 1280×480 | 左+右 | 640×480 | 30/60 |
| 2 | 1280×720 | **仅左** | 1280×720 | 30 |
| 3 | 2560×720 | 左+右 | 1280×720 | 30 |

---

## 服务

```bash
ros2 service call /mynteye_wrapper_d/get_params \
  mynteye_wrapper_d/srv/GetParams "{key: 0}"
```

---

## 调试

```bash
source wrappers/ros2/ros2_env.sh

ros2 topic list | grep mynteye
ros2 topic hz /mynteye/left/image_color
ros2 topic hz /mynteye/depth/image_raw
ros2 topic hz /mynteye/points/data_raw
ros2 topic hz /mynteye/imu/data_raw

sudo apt install -y ros-humble-rqt-image-view
ros2 run rqt_image_view rqt_image_view
```

不建议对 IMU 使用 `ros2 topic echo`，请用 `ros2 topic hz`。

---

## 常见问题

### `VIDIOC_S_FMT: Device or resource busy`

```bash
./scripts/stop_mynteye.sh
```

每个相机只 launch **一次**。

### 深度流为空或 `Open device failed`

1. 确认 USB 3.0 接口。
2. 拔掉其它摄像头，使 MYNT 位于 `/dev/video0`–`/dev/video3`。
3. `./scripts/patch_espdi_video_scan.sh`，再 `./scripts/check_mynt_depth.sh`。
4. 重新编译：`make ros2`。

### `ros2 topic` 报 `geometry_msgs` 错误

```bash
source wrappers/ros2/ros2_env.sh
```

### mono 图无 IR 点阵

Mono 为彩色灰度图。深度结果见 `/mynteye/depth/image_raw`。

### 修改代码后重新编译

```bash
make ros2
source wrappers/ros2/ros2_env.sh
```

---

## 辅助脚本

| 脚本 | 用途 |
|------|------|
| `scripts/stop_mynteye.sh` | 停止节点并释放相机 |
| `wrappers/ros2/ros2_env.sh` | 加载 ROS2 + 工作空间 |
| `scripts/check_mynt_depth.sh` | 原生深度自检 |
| `scripts/patch_espdi_video_scan.sh` | 扩展 eSPDI 扫描范围 |
| `wrappers/ros2/build.sh` | 仅编译 ROS2 包 |

---

## 许可

Apache License 2.0 — 见 [LICENSE](LICENSE)。

基于 Slightech MYNT-EYE-D-SDK（Apache 2.0）修改。

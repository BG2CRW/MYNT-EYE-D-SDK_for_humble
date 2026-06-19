# MYNT EYE D — ROS2 Humble Driver

**English** | [中文](README_CN.md)

ROS2 Humble driver for MYNT EYE D depth cameras on **Ubuntu 22.04**. Ported from the official ROS1 (Melodic) wrapper, with stability fixes for Linux 6.x and multi-USB-camera setups.

**Verified on**: Ubuntu 22.04 · ROS2 Humble · Kernel 6.8 · MYNT-EYE-D1000

## Features

| Feature | Status |
|---------|--------|
| Left/right color and mono images | ✅ |
| Depth map + colored point cloud | ✅ |
| IMU (~200 Hz) | ✅ |
| Left + right + depth (L+R+D) | ✅ |
| RViz2 visualization | ✅ |
| Auto fallback to color-only when depth fails | ✅ |

## Repository layout

```
MYNT-EYE-D-SDK/
├── src/mynteyed/          # SDK sources
├── wrappers/ros2/         # ROS2 package mynteye_wrapper_d
├── wrappers/ros/          # Original ROS1 wrapper (Melodic)
└── scripts/               # Helper scripts
```

---

## Installation

### Step 1 — System requirements

| Item | Requirement |
|------|-------------|
| OS | Ubuntu 22.04 (Jammy) |
| ROS | ROS 2 Humble |
| Camera | MYNT-EYE-D1000 or other D-series (USB 3.0) |
| Connection | USB 3.0 port (required for depth stream) |

### Step 2 — Install ROS 2 Humble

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

Add to `~/.bashrc` if you want ROS 2 in every new shell:

```bash
source /opt/ros/humble/setup.bash
```

### Step 3 — Clone the repository

```bash
git clone <repository-url> MYNT-EYE-D-SDK
cd MYNT-EYE-D-SDK
```

Replace `<repository-url>` with your Git remote URL.

### Step 4 — Install build dependencies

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

### Step 5 — Configure USB permissions

```bash
sudo cp scripts/config/mynteye-d1000.rules \
  /etc/udev/rules.d/mynteye-d1000.rules

sudo udevadm control --reload-rules
sudo udevadm trigger
```

**Unplug and replug the camera** after this step.

Verify the device:

```bash
lsusb | grep -E '0483:5720|1e4e:0120'
v4l2-ctl --list-devices
```

### Step 6 — Build the SDK and ROS2 driver

If you use Conda, deactivate before building:

```bash
conda deactivate   # skip if not using Conda
```

From the SDK root:

```bash
make init    # first time: extra deps and permission check
make ros2    # SDK → _install/ ; ROS2 → wrappers/ros2/install/
```

Equivalent step-by-step:

```bash
make init
make build
make install_local
./wrappers/ros2/build.sh
```

Build outputs:

```
_install/                    # SDK libraries
wrappers/ros2/install/       # ROS2 workspace
```

### Step 7 — Verify depth (recommended)

MYNT depth needs the camera at low `/dev/video*` indices (`/dev/video0`–`/dev/video3`). Unplug other USB cameras first, then replug MYNT.

```bash
./scripts/check_mynt_depth.sh
```

Expected: `Open device success` and depth resolution such as `1280x720`.

If depth fails at a high video index, apply the eSPDI patch:

```bash
./scripts/patch_espdi_video_scan.sh
./scripts/check_mynt_depth.sh
```

### Step 8 — Load the ROS2 environment

**Run in every new terminal** before `ros2` commands. Sources ROS 2 Humble and the local workspace; filters Conda / Isaac Sim `LD_LIBRARY_PATH` pollution:

```bash
source wrappers/ros2/ros2_env.sh
```

Optional alias in `~/.bashrc`:

```bash
alias mynteye_env='source /path/to/MYNT-EYE-D-SDK/wrappers/ros2/ros2_env.sh'
```

---

## Run the driver

### Start the node

```bash
./scripts/stop_mynteye.sh
source wrappers/ros2/ros2_env.sh

ros2 launch mynteye_wrapper_d mynteye.launch.py
```

### RViz (separate terminal)

```bash
source wrappers/ros2/ros2_env.sh
ros2 launch mynteye_wrapper_d display.launch.py
```

### Verify data

```bash
source wrappers/ros2/ros2_env.sh

ros2 topic list | grep mynteye
ros2 topic hz /mynteye/left/image_color
ros2 topic hz /mynteye/depth/image_raw
ros2 topic hz /mynteye/imu/data_raw
```

Typical rates: color ~30 Hz, depth ~5–6 Hz, IMU ~200 Hz.

---

## Common launch modes

### Left eye + depth + point cloud (default)

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py \
  dev_mode:=2 stream_mode:=2 framerate:=30
```

### Left + right + depth + point cloud (L+R+D)

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py \
  dev_mode:=2 stream_mode:=3 framerate:=30
```

### Color only

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py dev_mode:=0
```

### 1280×480 stereo + depth

```bash
ros2 launch mynteye_wrapper_d mynteye.launch.py \
  dev_mode:=2 stream_mode:=1 framerate:=30
```

---

## ROS topics

| Topic | Type | Description |
|-------|------|-------------|
| `/mynteye/left/image_color` | `sensor_msgs/Image` + `CameraInfo` | Left color |
| `/mynteye/right/image_color` | `sensor_msgs/Image` + `CameraInfo` | Right color (`stream_mode=3` or `1`) |
| `/mynteye/left/image_mono` | `sensor_msgs/Image` | Left mono |
| `/mynteye/right/image_mono` | `sensor_msgs/Image` | Right mono |
| `/mynteye/depth/image_raw` | `sensor_msgs/Image` + `CameraInfo` | 16-bit depth (mm) |
| `/mynteye/points/data_raw` | `sensor_msgs/PointCloud2` | Colored point cloud |
| `/mynteye/imu/data_raw` | `sensor_msgs/Imu` | Raw IMU |
| `/mynteye/imu/data_raw_processed` | `sensor_msgs/Imu` | Processed IMU |
| `/mynteye/temp/data_raw` | `mynteye_wrapper_d/Temp` | Sensor temperature |

### TF frames

| Frame | Description |
|-------|-------------|
| `mynteye_link_frame` | Camera base |
| `mynteye_left_color_frame` | Left optical frame |
| `mynteye_right_color_frame` | Right optical frame |
| `mynteye_depth_frame` | Depth optical frame |
| `mynteye_imu_frame` | IMU frame |

---

## Parameters

Launch: `wrappers/ros2/src/mynteye_wrapper_d/launch/mynteye.launch.py`  
Defaults: `wrappers/ros2/src/mynteye_wrapper_d/config/mynteye.yaml`

| Parameter | Default | Description |
|-----------|---------|-------------|
| `dev_index` | `0` | Device index |
| `dev_mode` | `2` | `0` color · `1` depth · `2` color+depth |
| `stream_mode` | `2` | See table below |
| `framerate` | `30` | Frame rate; use 30 with `stream_mode=3` |
| `color_mode` | `0` | `0` raw · `1` rectified |
| `depth_mode` | `0` | `0` raw (point cloud) · `1` colorized |
| `depth_type` | `0` | Depth encoding |
| `color_stream_format` | `1` | `0` MJPG · `1` YUYV |
| `depth_stream_format` | `1` | Must be YUYV |
| `ir_intensity` | `4` | IR strength 0–10 |
| `ir_depth_only` | `false` | `true` hides IR from color images |
| `points_frequency` | `10` | Point cloud rate (Hz) |
| `points_factor` | `1000.0` | Depth mm → m |
| `enable_imu_on_start` | `true` | Publish IMU on startup |
| `enable_depth_on_start` | `true` | Publish depth/point cloud on startup |
| `imu_timestamp_align` | `true` | Align IMU timestamps |

### stream_mode

| Value | Resolution | Stereo | Depth | Typical fps |
|-------|------------|--------|-------|-------------|
| 0 | 640×480 | left | 640×480 | 30/60 |
| 1 | 1280×480 | L+R | 640×480 | 30/60 |
| 2 | 1280×720 | **left only** | 1280×720 | 30 |
| 3 | 2560×720 | L+R | 1280×720 | 30 |

---

## Services

```bash
ros2 service call /mynteye_wrapper_d/get_params \
  mynteye_wrapper_d/srv/GetParams "{key: 0}"
```

---

## Debugging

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

Do not use `ros2 topic echo` on IMU (high rate). Use `ros2 topic hz`.

---

## Troubleshooting

### `VIDIOC_S_FMT: Device or resource busy`

```bash
./scripts/stop_mynteye.sh
```

Run only **one** launch per camera.

### Depth empty or `Open device failed`

1. Use USB 3.0.
2. Unplug other cameras so MYNT is at `/dev/video0`–`/dev/video3`.
3. `./scripts/patch_espdi_video_scan.sh` then `./scripts/check_mynt_depth.sh`.
4. Rebuild: `make ros2`.

### `geometry_msgs` errors with `ros2 topic`

```bash
source wrappers/ros2/ros2_env.sh
```

### No IR dots on mono images

Mono is grayscale from color, not IR. Depth is on `/mynteye/depth/image_raw`.

### Rebuild after changes

```bash
make ros2
source wrappers/ros2/ros2_env.sh
```

---

## Helper scripts

| Script | Purpose |
|--------|---------|
| `scripts/stop_mynteye.sh` | Stop nodes and release camera |
| `wrappers/ros2/ros2_env.sh` | Source ROS2 + workspace (clean paths) |
| `scripts/check_mynt_depth.sh` | Native depth self-test |
| `scripts/patch_espdi_video_scan.sh` | Extend eSPDI video scan range |
| `wrappers/ros2/build.sh` | Build ROS2 package only |

---

## License

Apache License 2.0 — see [LICENSE](LICENSE).

Based on Slightech MYNT-EYE-D-SDK (Apache 2.0).

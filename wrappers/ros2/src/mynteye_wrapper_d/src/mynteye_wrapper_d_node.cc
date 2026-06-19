// Copyright 2018 Slightech Co., Ltd. All rights reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
#include <rclcpp/rclcpp.hpp>

#include <cv_bridge/cv_bridge.h>
#include <image_transport/image_transport.hpp>
#include <sensor_msgs/image_encodings.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <mynteye_wrapper_d/srv/get_params.hpp>
#include <mynteye_wrapper_d/msg/temp.hpp>

#include <map>
#include <memory>
#include <chrono>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include <opencv2/opencv.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "mynteyed/camera.h"
#include "mynteyed/utils.h"
#include "pointcloud_generator.h"

#define CONFIGURU_IMPLEMENTATION 1
#include "configuru.hpp"
using namespace configuru;  // NOLINT

MYNTEYE_BEGIN_NAMESPACE

namespace {

void matrix_3x1(const double (*src1)[3], const double (*src2)[1],
    double (*dst)[1]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 1; j++) {
      for (int k = 0; k < 3; k++) {
        dst[i][j] += src1[i][k] * src2[k][j];
      }
    }
  }
}

void matrix_3x3(const double (*src1)[3], const double (*src2)[3],
    double (*dst)[3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      for (int k = 0; k < 3; k++) {
        dst[i][j] += src1[i][k] * src2[k][j];
      }
    }
  }
}

}  // namespace

namespace enc = sensor_msgs::image_encodings;

class MYNTEYEWrapperNode : public rclcpp::Node {
 public:
  MYNTEYEWrapperNode()
  : Node("mynteye_wrapper_d"),
    skip_tag_(-1),
    skip_tmp_left_tag_(0),
    skip_tmp_right_tag_(0),
    motion_intrinsics_enabled_(false),
    depth_stream_available_(false) {
    loadParameters();
  }

  void setup() {
    std::string dashes(30, '-');

    mynteye_.reset(new Camera);
    {
      auto dev_infos = mynteye_->GetDeviceInfos();
      size_t n = dev_infos.size();
      if (n <= 0 || dev_index_ < 0 || dev_index_ >= static_cast<int>(n)) {
        RCLCPP_ERROR(get_logger(), "Device not found, index: %d", dev_index_);
        return;
      }

      RCLCPP_INFO(get_logger(), "%s", dashes.c_str());
      RCLCPP_INFO(get_logger(), "Device Information");
      RCLCPP_INFO(get_logger(), "%s", dashes.c_str());
      for (auto &&info : dev_infos) {
        std::ostringstream oss;
        oss << info;
        RCLCPP_INFO(get_logger(), "%d | %s", info.index, oss.str().c_str());
      }
      RCLCPP_INFO(get_logger(), "%s", dashes.c_str());

      params_.dev_index = dev_index_;
    }
    spec_version_ = mynteye_->GetDescriptors()->spec_version;
    {
      std::vector<StreamInfo> color_infos;
      std::vector<StreamInfo> depth_infos;
      mynteye_->GetStreamInfos(dev_index_, &color_infos, &depth_infos);

      RCLCPP_INFO(get_logger(), "Color Stream Information");
      RCLCPP_INFO(get_logger(), "%s", dashes.c_str());
      for (auto &&info : color_infos) {
        std::ostringstream oss;
        oss << info;
        RCLCPP_INFO(get_logger(), "%d | %s", info.index, oss.str().c_str());
      }
      RCLCPP_INFO(get_logger(), "%s", dashes.c_str());

      RCLCPP_INFO(get_logger(), "Depth Stream Information");
      RCLCPP_INFO(get_logger(), "%s", dashes.c_str());
      for (auto &&info : depth_infos) {
        std::ostringstream oss;
        oss << info;
        RCLCPP_INFO(get_logger(), "%d | %s", info.index, oss.str().c_str());
      }
      RCLCPP_INFO(get_logger(), "%s", dashes.c_str());

      depth_stream_available_ = !depth_infos.empty();
      if (!depth_stream_available_ &&
          (dev_mode_ == static_cast<int>(DeviceMode::DEVICE_ALL) ||
           dev_mode_ == static_cast<int>(DeviceMode::DEVICE_DEPTH))) {
        RCLCPP_WARN(get_logger(),
            "No depth streams reported by the device. "
            "Opening in color-only mode (dev_mode=0).");
        dev_mode_ = static_cast<int>(DeviceMode::DEVICE_COLOR);
      }
    }

    pub_mesh_ = create_publisher<visualization_msgs::msg::Marker>("camera_mesh", 10);
    if (!mesh_file_.empty()) {
      mesh_msg_.mesh_resource = "package://mynteye_wrapper_d/mesh/" + mesh_file_;
    } else {
      RCLCPP_INFO(get_logger(),
          "no mesh found for visualisation, set ros param mesh_file, if desired");
      mesh_msg_.mesh_resource = "";
    }

    get_params_service_ = create_service<mynteye_wrapper_d::srv::GetParams>(
        "get_params",
        std::bind(&MYNTEYEWrapperNode::getParams, this,
            std::placeholders::_1, std::placeholders::_2));
    RCLCPP_INFO(get_logger(), "Advertised service get_params");

    params_.framerate = framerate_;
    params_.dev_mode = static_cast<DeviceMode>(dev_mode_);
    params_.color_mode = static_cast<ColorMode>(color_mode_);
    params_.stream_mode = static_cast<StreamMode>(stream_mode_);
    params_.color_stream_format = static_cast<StreamFormat>(color_stream_format_);
    params_.depth_stream_format = static_cast<StreamFormat>(depth_stream_format_);
    params_.state_ae = state_ae_;
    params_.state_awb = state_awb_;
    params_.ir_intensity = ir_intensity_;
    params_.ir_depth_only = ir_depth_only_;

    mynteye_->EnableProcessMode(ProcessMode::PROC_NONE);

    image_transport::ImageTransport it(shared_from_this());
    pub_left_mono_ = it.advertise(left_mono_topic_, 1);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", left_mono_topic_.c_str());
    pub_left_color_ = it.advertiseCamera(left_color_topic_, 1);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", left_color_topic_.c_str());
    pub_right_mono_ = it.advertise(right_mono_topic_, 1);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", right_mono_topic_.c_str());
    pub_right_color_ = it.advertiseCamera(right_color_topic_, 1);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", right_color_topic_.c_str());
    pub_depth_ = it.advertiseCamera(depth_topic_, 1);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", depth_topic_.c_str());
    pub_points_ = create_publisher<sensor_msgs::msg::PointCloud2>(points_topic_, 1);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", points_topic_.c_str());
    pub_imu_ = create_publisher<sensor_msgs::msg::Imu>(imu_topic_, 100);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", imu_topic_.c_str());
    pub_imu_processed_ = create_publisher<sensor_msgs::msg::Imu>(imu_processed_topic_, 100);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", imu_processed_topic_.c_str());
    pub_temp_ = create_publisher<mynteye_wrapper_d::msg::Temp>(temp_topic_, 100);
    RCLCPP_INFO(get_logger(), "Advertised on topic %s", temp_topic_.c_str());

    detectSubscribers();
    openDevice();

    timer_ = create_wall_timer(
        std::chrono::milliseconds(1000 / std::max(1, framerate_)),
        std::bind(&MYNTEYEWrapperNode::onTimer, this));
  }

  ~MYNTEYEWrapperNode() override {
    closeDevice();
    mynteye_.reset(nullptr);
    motion_intrinsics_ = nullptr;
    motion_intrinsics_enabled_ = false;
  }

 private:
  void loadParameters() {
    dev_index_ = declare_parameter("dev_index", 0);
    framerate_ = declare_parameter("framerate", 10);
    int ros_output_framerate = declare_parameter("ros_output_framerate", -1);
    dev_mode_ = declare_parameter("dev_mode", 2);
    color_mode_ = declare_parameter("color_mode", 0);
    depth_mode_ = declare_parameter("depth_mode", 0);
    stream_mode_ = declare_parameter("stream_mode", 3);
    color_stream_format_ = declare_parameter("color_stream_format", 0);
    depth_stream_format_ = declare_parameter("depth_stream_format", 0);
    state_ae_ = declare_parameter("state_ae", true);
    state_awb_ = declare_parameter("state_awb", true);
    ir_intensity_ = declare_parameter("ir_intensity", 0);
    enable_imu_on_start_ = declare_parameter("enable_imu_on_start", true);
    enable_depth_on_start_ = declare_parameter("enable_depth_on_start", true);
    ir_depth_only_ = declare_parameter("ir_depth_only", true);
    depth_type_ = declare_parameter("depth_type", 0);
    imu_timestamp_align_ = declare_parameter("imu_timestamp_align", false);

    points_frequency_ = declare_parameter("points_frequency",
        static_cast<int>(DEFAULT_POINTS_FREQUENCE));
    points_factor_ = declare_parameter("points_factor", DEFAULT_POINTS_FACTOR);
    gravity_ = declare_parameter("gravity", 9.8);

    if (ros_output_framerate > 0 && ros_output_framerate < 7) {
      skip_tag_ = ros_output_framerate;
    }

    base_frame_id_ = declare_parameter("base_frame_id", std::string("mynteye_link"));
    left_mono_frame_id_ = declare_parameter("left_mono_frame", std::string("mynteye_left_mono_frame"));
    left_color_frame_id_ = declare_parameter("left_color_frame", std::string("mynteye_left_color_frame"));
    right_mono_frame_id_ = declare_parameter("right_mono_frame", std::string("mynteye_right_mono_frame"));
    right_color_frame_id_ = declare_parameter("right_color_frame", std::string("mynteye_right_color_frame"));
    depth_frame_id_ = declare_parameter("depth_frame", std::string("mynteye_depth_frame"));
    points_frame_id_ = declare_parameter("points_frame", std::string("mynteye_points_frame"));
    imu_frame_id_ = declare_parameter("imu_frame", std::string("mynteye_imu_frame"));
    temp_frame_id_ = declare_parameter("temp_frame", std::string("mynteye_temp_frame"));
    imu_frame_processed_id_ = declare_parameter("imu_frame_processed", std::string("mynteye_imu_frame_processed"));

    left_mono_topic_ = declare_parameter("left_mono_topic", std::string("mynteye/left/image_mono"));
    left_color_topic_ = declare_parameter("left_color_topic", std::string("mynteye/left/image_color"));
    right_mono_topic_ = declare_parameter("right_mono_topic", std::string("mynteye/right/image_mono"));
    right_color_topic_ = declare_parameter("right_color_topic", std::string("mynteye/right/image_color"));
    depth_topic_ = declare_parameter("depth_topic", std::string("mynteye/depth"));
    points_topic_ = declare_parameter("points_topic", std::string("mynteye/points"));
    imu_topic_ = declare_parameter("imu_topic", std::string("mynteye/imu"));
    temp_topic_ = declare_parameter("temp_topic", std::string("mynteye/temp"));
    imu_processed_topic_ = declare_parameter("imu_processed_topic", std::string("mynteye/imu_processed"));
    mesh_file_ = declare_parameter("mesh_file", std::string(""));
  }

  void onTimer() {
    publishMesh();
    detectSubscribers();
  }

  void detectSubscribers() {
    bool left_mono_sub = pub_left_mono_.getNumSubscribers() > 0;
    bool left_color_sub = pub_left_color_.getNumSubscribers() > 0;
    bool right_mono_sub = pub_right_mono_.getNumSubscribers() > 0;
    bool right_color_sub = pub_right_color_.getNumSubscribers() > 0;
    bool depth_sub = pub_depth_.getNumSubscribers() > 0;
    bool points_sub = pub_points_->get_subscription_count() > 0;
    bool imu_sub = pub_imu_->get_subscription_count() > 0;
    bool temp_sub = pub_temp_->get_subscription_count() > 0;
    bool imu_processed_sub = pub_imu_processed_->get_subscription_count() > 0;

    const bool depth_mode =
        params_.dev_mode == DeviceMode::DEVICE_ALL ||
        params_.dev_mode == DeviceMode::DEVICE_DEPTH;
    if (enable_depth_on_start_ && depth_mode) {
      depth_sub = true;
      points_sub = true;
      left_color_sub = true;
    }

    bool left_sub = left_mono_sub || left_color_sub;
    bool right_sub = right_mono_sub || right_color_sub;

    std::lock_guard<std::mutex> lock(mutex_sub_result_);
    if (left_sub != sub_result_.left ||
        right_sub != sub_result_.right ||
        depth_sub != sub_result_.depth ||
        points_sub != sub_result_.points) {
      if (left_sub || right_sub || depth_sub || points_sub) {
        if (mynteye_->IsImageInfoSupported()) {
          mynteye_->EnableImageInfo(true);
        }
      } else {
        mynteye_->DisableImageInfo();
      }
    }
    if (imu_sub != sub_result_.imu ||
        imu_processed_sub != sub_result_.imu_processed ||
        temp_sub != sub_result_.temp) {
      if (imu_sub || imu_processed_sub || temp_sub) {
        if (mynteye_->IsMotionDatasSupported()) {
          mynteye_->EnableMotionDatas(0);
        }
      } else if (!enable_imu_on_start_) {
        mynteye_->DisableMotionDatas();
      }
    }

    sub_result_ = {
      left_mono_sub, left_color_sub, right_mono_sub, right_color_sub,
      depth_sub, points_sub, imu_sub, temp_sub,
      imu_processed_sub, left_sub, right_sub,
    };
  }

  rclcpp::Time compatibleTimestamp(const int &frame_id) {
    static rclcpp::Time timestamp = now();
    static int id = 0;
    if (id != frame_id) {
      timestamp = now();
      id = frame_id;
    }
    return timestamp;
  }

  void openDevice() {
    if (mynteye_->IsOpened()) return;

    std::vector<ImageType> types{
      ImageType::IMAGE_LEFT_COLOR,
      ImageType::IMAGE_RIGHT_COLOR,
      ImageType::IMAGE_DEPTH,
    };
    for (auto&& type : types) {
      mynteye_->SetStreamCallback(type, [this](const StreamData& data) {
        if (!data.img) {
          return;
        }
        bool sub_result_left;
        bool sub_result_points;
        bool sub_result_left_color;
        bool sub_result_left_mono;
        bool sub_result_right;
        bool sub_result_right_color;
        bool sub_result_right_mono;
        bool sub_result_right_depth;
        {
          std::lock_guard<std::mutex> lock(mutex_sub_result_);
          sub_result_left = sub_result_.left;
          sub_result_points = sub_result_.points;
          sub_result_left_color = sub_result_.left_color;
          sub_result_left_mono = sub_result_.left_mono;
          sub_result_right = sub_result_.right;
          sub_result_right_color = sub_result_.right_color;
          sub_result_right_mono = sub_result_.right_mono;
          sub_result_right_depth = sub_result_.depth;
        }

        auto timestamp = data.img_info
          ? checkUpTimeStamp(data.img_info->timestamp, data.img->type())
          : compatibleTimestamp(data.img->frame_id());

        switch (data.img->type()) {
          case ImageType::IMAGE_LEFT_COLOR: {
            if (sub_result_left || sub_result_points) {
              publishLeft(data, timestamp, sub_result_left_color,
                  sub_result_left_mono);
            }
          } break;
          case ImageType::IMAGE_RIGHT_COLOR: {
            if (sub_result_right) {
              publishRight(data, timestamp, sub_result_right_color,
                  sub_result_right_mono);
            }
          } break;
          case ImageType::IMAGE_DEPTH: {
            if (sub_result_right_depth || sub_result_points) {
              publishDepth(data, timestamp);
            }
          } break;
          default:
            break;
        }
      });
    }

    mynteye_->SetMotionCallback([this](const MotionData& data) {
      bool sub_result_imu;
      bool sub_result_imu_processed;
      bool sub_result_temp;
      {
        std::lock_guard<std::mutex> lock(mutex_sub_result_);
        sub_result_imu = sub_result_.imu;
        sub_result_imu_processed = sub_result_.imu_processed;
        sub_result_temp = sub_result_.temp;
      }
      if (data.imu && (sub_result_imu ||
                       sub_result_imu_processed ||
                       sub_result_temp)) {
        if (data.imu->flag == MYNTEYE_IMU_ACCEL) {
          imu_accel_ = data.imu;
          if (imu_timestamp_align_) {
            publishAlignImu(sub_result_imu, sub_result_imu_processed, sub_result_temp);
          } else {
            publishImu(sub_result_imu, sub_result_imu_processed, sub_result_temp);
          }
        } else if (data.imu->flag == MYNTEYE_IMU_GYRO) {
          imu_gyro_ = data.imu;
          if (imu_timestamp_align_) {
            publishAlignImu(sub_result_imu, sub_result_imu_processed, sub_result_temp);
          } else {
            publishImu(sub_result_imu, sub_result_imu_processed, sub_result_temp);
          }
        } else if (data.imu->flag == MYNTEYE_IMU_ACCEL_GYRO_CALIB) {
          imu_accel_ = data.imu;
          imu_gyro_ = data.imu;
          if (imu_timestamp_align_) {
            publishAlignImu(sub_result_imu, sub_result_imu_processed, sub_result_temp);
          } else {
            publishImu(sub_result_imu, sub_result_imu_processed, sub_result_temp);
          }
        }
      }
    });

    mynteye_->Open(params_);
    if (!mynteye_->IsOpened() &&
        (params_.dev_mode == DeviceMode::DEVICE_ALL ||
         params_.dev_mode == DeviceMode::DEVICE_DEPTH)) {
      RCLCPP_WARN(get_logger(),
          "Failed to open with depth (dev_mode=%d). "
          "Depth may be unavailable on this kernel. Retrying color-only mode.",
          static_cast<int>(params_.dev_mode));
      mynteye_->Close();
      std::this_thread::sleep_for(std::chrono::milliseconds(300));
      params_.dev_mode = DeviceMode::DEVICE_COLOR;
      dev_mode_ = static_cast<int>(DeviceMode::DEVICE_COLOR);
      mynteye_->Open(params_);
    }
    if (!mynteye_->IsOpened()) {
      RCLCPP_ERROR(get_logger(), "Open camera failed");
      return;
    }
    if (params_.dev_mode == DeviceMode::DEVICE_COLOR) {
      RCLCPP_WARN(get_logger(),
          "Running in color-only mode. Depth/point cloud topics will be inactive.");
    }
    if (params_.stream_mode == StreamMode::STREAM_1280x720) {
      RCLCPP_WARN(get_logger(),
          "stream_mode=2 (1280x720) is left eye only. "
          "Use stream_mode:=3 (2560x720) for right/color stereo topics.");
    }
    RCLCPP_INFO(get_logger(), "Open camera success");

    if (enable_imu_on_start_ && mynteye_->IsMotionDatasSupported()) {
      mynteye_->EnableMotionDatas(0);
      RCLCPP_INFO(get_logger(), "IMU stream enabled on %s", imu_topic_.c_str());
    } else if (!mynteye_->IsMotionDatasSupported()) {
      RCLCPP_WARN(get_logger(), "This device does not support motion (IMU) data.");
    }

    if (enable_depth_on_start_ &&
        params_.dev_mode != DeviceMode::DEVICE_COLOR) {
      detectSubscribers();
      RCLCPP_INFO(get_logger(),
          "Depth/point cloud publishing enabled (%s, %s)",
          depth_topic_.c_str(), points_topic_.c_str());
    }

    bool in_ok;
    auto&& in = mynteye_->GetStreamIntrinsics(params_.stream_mode, &in_ok);
    if (in_ok) {
      RCLCPP_INFO(get_logger(), "Camera info is created");
    } else {
      RCLCPP_WARN(get_logger(), "Camera info is null, use default parameters.");
    }
    left_info_ptr_ = createCameraInfo(in.left);
    right_info_ptr_ = createCameraInfo(in.right);
    depth_info_ptr_ = createCameraInfo(in.left);

    bool motion_ok;
    if (motion_intrinsics_ == nullptr) {
      motion_intrinsics_ = std::make_shared<MotionIntrinsics>();
    }
    *motion_intrinsics_ = mynteye_->GetMotionIntrinsics(&motion_ok);
    motion_intrinsics_enabled_ = motion_ok;
    if (!motion_ok) {
      RCLCPP_WARN(get_logger(), "This device does not support motion intrinsics.");
    }

    pointcloud_generator_.reset();
    if (params_.dev_mode != DeviceMode::DEVICE_COLOR) {
      pointcloud_generator_.reset(new PointCloudGenerator(in.left,
          [this](sensor_msgs::msg::PointCloud2 msg) {
            msg.header.frame_id = points_frame_id_;
            pub_points_->publish(msg);
          }, points_factor_, points_frequency_));
      if (in.left.fx <= 0.0 || in.left.fy <= 0.0) {
        RCLCPP_WARN(get_logger(),
            "Invalid camera intrinsics (fx=%.2f fy=%.2f), point cloud may be wrong.",
            in.left.fx, in.left.fy);
      }
    }
  }

  void closeDevice() {
    if (mynteye_) {
      mynteye_->Close();
    }
  }

  void publishLeft(const StreamData& data, const rclcpp::Time &timestamp,
      bool color_sub, bool mono_sub) {
    if (skip_tag_ > 0) {
      if (skip_tmp_left_tag_ == 0) {
        skip_tmp_left_tag_ = skip_tag_;
      } else {
        skip_tmp_left_tag_--;
        return;
      }
    }
    publishColor(data, timestamp, left_info_ptr_,
        pub_left_color_, color_sub, left_color_frame_id_,
        pub_left_mono_, mono_sub, left_mono_frame_id_, true);
  }

  void publishRight(const StreamData& data, const rclcpp::Time &timestamp,
      bool color_sub, bool mono_sub) {
    if (skip_tag_ > 0) {
      if (skip_tmp_right_tag_ == 0) {
        skip_tmp_right_tag_ = skip_tag_;
      } else {
        skip_tmp_right_tag_--;
        return;
      }
    }
    publishColor(data, timestamp, right_info_ptr_,
        pub_right_color_, color_sub, right_color_frame_id_,
        pub_right_mono_, mono_sub, right_mono_frame_id_, false);
  }

  void publishColor(const StreamData& data,
      const rclcpp::Time &timestamp,
      const sensor_msgs::msg::CameraInfo::SharedPtr& info,
      const image_transport::CameraPublisher& pub_color, bool color_sub,
      const std::string& color_frame_id,
      const image_transport::Publisher& pub_mono, bool mono_sub,
      const std::string& mono_frame_id, bool is_left) {

    if (!data.img) {
      return;
    }
    auto color_img = data.img->To(ImageFormat::COLOR_BGR);
    if (!color_img) {
      return;
    }
    auto&& mat = color_img->ToMat();
    if (mat.empty()) {
      return;
    }

    if (color_sub) {
      std_msgs::msg::Header header;
      header.stamp = timestamp;
      header.frame_id = color_frame_id;

      auto msg = cv_bridge::CvImage(header, enc::BGR8, mat).toImageMsg();
      if (info) {
        auto info_msg = *info;
        info_msg.header.stamp = msg->header.stamp;
        info_msg.header.frame_id = color_frame_id;
        pub_color.publish(*msg, info_msg);
      } else {
        sensor_msgs::msg::CameraInfo empty_info;
        pub_color.publish(*msg, empty_info);
      }
    }
    if (mono_sub) {
      std_msgs::msg::Header header;
      header.stamp = timestamp;
      header.frame_id = mono_frame_id;

      cv::Mat dst;
      cv::cvtColor(mat, dst, cv::COLOR_BGR2GRAY);
      auto msg = cv_bridge::CvImage(header, enc::MONO8, dst).toImageMsg();
      pub_mono.publish(msg);
    }
    bool sub_result_points;
    {
      std::lock_guard<std::mutex> lock(mutex_sub_result_);
      sub_result_points = sub_result_.points;
    }
    if (is_left && sub_result_points) {
      std::lock_guard<std::mutex> lock(mutex_color_);
      points_color_ = mat;
      publishPoints(timestamp);
    }
  }

  void publishDepth(const StreamData& data, const rclcpp::Time &timestamp) {
    std_msgs::msg::Header header;
    header.stamp = timestamp;
    header.frame_id = depth_frame_id_;

    auto info = depth_info_ptr_;
    if (info) {
      info->header.stamp = header.stamp;
      info->header.frame_id = depth_frame_id_;
    }
    if (!data.img) {
      return;
    }
    auto depth_img = data.img->To(ImageFormat::DEPTH_RAW);
    if (!depth_img) {
      return;
    }
    auto&& mat = depth_img->ToMat();
    if (mat.empty()) {
      return;
    }
    sensor_msgs::msg::Image::SharedPtr msg;
    if (depth_type_ == 0) {
      msg = cv_bridge::CvImage(header, enc::MONO16, mat).toImageMsg();
    } else {
      msg = cv_bridge::CvImage(header, enc::TYPE_16UC1, mat).toImageMsg();
    }
    if (info) {
      pub_depth_.publish(*msg, *info);
    } else {
      sensor_msgs::msg::CameraInfo empty_info;
      pub_depth_.publish(*msg, empty_info);
    }

    bool sub_result_points;
    {
      std::lock_guard<std::mutex> lock(mutex_sub_result_);
      sub_result_points = sub_result_.points;
    }
    if (sub_result_points) {
      std::lock_guard<std::mutex> lock(mutex_color_);
      points_depth_ = mat;
      publishPoints(timestamp);
    }
  }

  void publishPoints(rclcpp::Time stamp) {
    if (!pointcloud_generator_ || points_color_.empty() || points_depth_.empty()) {
      return;
    }
    pointcloud_generator_->Push(points_color_, points_depth_, stamp);
    points_color_.release();
    points_depth_.release();
  }

  void timestampAlign() {
    static bool get_first_acc = false;
    static bool get_first_gyro = false;
    static bool has_gyro = false;
    static ImuData acc;
    static ImuData gyro;

    if (!get_first_acc && imu_accel_ != nullptr) {
      acc = *imu_accel_;
      imu_accel_ = nullptr;
      get_first_acc = true;
      return;
    }

    if (!get_first_gyro && imu_gyro_ != nullptr) {
      gyro = *imu_gyro_;
      imu_gyro_ = nullptr;
      get_first_gyro = true;
      return;
    }

    if (imu_accel_ != nullptr) {
      if (!has_gyro) {
        acc = *imu_accel_;
        imu_accel_ = nullptr;
        return;
      }

      if (acc.timestamp <= gyro.timestamp) {
        ImuData acc_temp;
        acc_temp = *imu_accel_;
        acc_temp.timestamp = gyro.timestamp;

        double k = static_cast<double>(imu_accel_->timestamp - acc.timestamp);
        k = static_cast<double>(gyro.timestamp - acc.timestamp) / k;

        acc_temp.accel[0] = acc.accel[0] +
          (imu_accel_->accel[0] - acc.accel[0]) * k;
        acc_temp.accel[1] = acc.accel[1] +
          (imu_accel_->accel[1] - acc.accel[1]) * k;
        acc_temp.accel[2] = acc.accel[2] +
          (imu_accel_->accel[2] - acc.accel[2]) * k;

        acc = *imu_accel_;
        *imu_accel_ = acc_temp;
        imu_gyro_.reset(new ImuData(gyro));
        has_gyro = false;
        return;
      } else {
        acc = *imu_accel_;
        imu_accel_ = nullptr;
        return;
      }
    }

    if (imu_gyro_ != nullptr) {
      has_gyro = true;
      gyro = *imu_gyro_;
      imu_gyro_ = nullptr;
      return;
    }
  }

  void publishAlignImu(bool imu_sub, bool imu_processed_sub, bool temp_sub) {
    if (spec_version_ <= Version(1, 0)) {
      timestampAlign();
    }

    if (imu_accel_ == nullptr || imu_gyro_ == nullptr) {
      return;
    }

    rclcpp::Time stamp = checkUpImuTimeStamp(imu_accel_->timestamp);

    if (imu_sub) {
      auto msg = getImuMsgFromData(now(), imu_frame_id_, *imu_accel_, *imu_gyro_);
      msg.header.stamp = stamp;
      pub_imu_->publish(msg);
    }

    if (motion_intrinsics_enabled_ && imu_processed_sub) {
      auto data_acc1 = ProcImuTempDrift(*imu_accel_);
      auto data_gyr1 = ProcImuTempDrift(*imu_gyro_);
      auto data_acc2 = ProcImuAssembly(data_acc1);
      auto data_gyr2 = ProcImuAssembly(data_gyr1);
      auto msg = getImuMsgFromData(now(), imu_frame_processed_id_, data_acc2, data_gyr2);
      msg.header.stamp = stamp;
      pub_imu_processed_->publish(msg);
    }

    if (temp_sub) {
      auto msg = getTempMsgFromData(now(), temp_frame_id_, *imu_accel_);
      msg.header.stamp = stamp;
      pub_temp_->publish(msg);
    }

    imu_accel_ = nullptr;
    imu_gyro_ = nullptr;
  }

  void publishImu(bool imu_sub, bool imu_processed_sub, bool temp_sub) {
    if (imu_accel_ == nullptr || imu_gyro_ == nullptr) {
      return;
    }

    rclcpp::Time stamp = checkUpImuTimeStamp(imu_accel_->timestamp);

    if (imu_sub) {
      auto msg = getImuMsgFromData(now(), imu_frame_id_, *imu_accel_, *imu_gyro_);
      msg.header.stamp = stamp;
      pub_imu_->publish(msg);
    }

    if (motion_intrinsics_enabled_ && imu_processed_sub) {
      auto data_acc1 = ProcImuTempDrift(*imu_accel_);
      auto data_gyr1 = ProcImuTempDrift(*imu_gyro_);
      auto data_acc2 = ProcImuAssembly(data_acc1);
      auto data_gyr2 = ProcImuAssembly(data_gyr1);
      auto msg = getImuMsgFromData(now(), imu_frame_processed_id_, data_acc2, data_gyr2);
      msg.header.stamp = stamp;
      pub_imu_processed_->publish(msg);
    }

    if (temp_sub) {
      auto msg = getTempMsgFromData(now(), temp_frame_id_, *imu_accel_);
      msg.header.stamp = stamp;
      pub_temp_->publish(msg);
    }

    imu_accel_ = nullptr;
    imu_gyro_ = nullptr;
  }

  sensor_msgs::msg::Imu getImuMsgFromData(const rclcpp::Time& stamp,
      const std::string& frame_id,
      const ImuData& imu_accel, const ImuData& imu_gyro) {
    sensor_msgs::msg::Imu msg;
    msg.header.stamp = stamp;
    msg.header.frame_id = frame_id;

    msg.linear_acceleration.x = imu_accel.accel[0] * gravity_;
    msg.linear_acceleration.y = imu_accel.accel[1] * gravity_;
    msg.linear_acceleration.z = imu_accel.accel[2] * gravity_;

    msg.angular_velocity.x = imu_gyro.gyro[0] * M_PI / 180;
    msg.angular_velocity.y = imu_gyro.gyro[1] * M_PI / 180;
    msg.angular_velocity.z = imu_gyro.gyro[2] * M_PI / 180;

    return msg;
  }

  mynteye_wrapper_d::msg::Temp getTempMsgFromData(const rclcpp::Time& stamp,
      const std::string& frame_id, const ImuData& imu_accel) {
    mynteye_wrapper_d::msg::Temp msg;
    msg.header.stamp = stamp;
    msg.header.frame_id = frame_id;
    msg.data = imu_accel.temperature;
    return msg;
  }

  sensor_msgs::msg::CameraInfo::SharedPtr createCameraInfo(const CameraIntrinsics& in) {
    auto camera_info = std::make_shared<sensor_msgs::msg::CameraInfo>();
    camera_info->width = in.width;
    camera_info->height = in.height;

    camera_info->k[0] = in.fx;
    camera_info->k[2] = in.cx;
    camera_info->k[4] = in.fy;
    camera_info->k[5] = in.cy;
    camera_info->k[8] = 1;

    camera_info->p[0] = in.p[0];
    camera_info->p[2] = in.p[2];
    camera_info->p[3] = in.p[3];
    camera_info->p[5] = in.p[5];
    camera_info->p[6] = in.p[6];
    camera_info->p[10] = in.p[10];

    camera_info->distortion_model = "plumb_bob";
    for (int i = 0; i < 5; i++) {
      camera_info->d.push_back(in.coeffs[i]);
    }

    camera_info->r[0] = in.r[0];
    camera_info->r[1] = in.r[1];
    camera_info->r[2] = in.r[2];
    camera_info->r[3] = in.r[3];
    camera_info->r[4] = in.r[4];
    camera_info->r[5] = in.r[5];
    camera_info->r[6] = in.r[6];
    camera_info->r[7] = in.r[7];
    camera_info->r[8] = in.r[8];

    return camera_info;
  }

  rclcpp::Time hardTimeToSoftTime(std::uint64_t _hard_time) {
    static bool isInited = false;
    static uint64_t hard_time_begin(0);
    static double soft_time_begin(0);
    if (false == isInited) {
      soft_time_begin = now().seconds();
      hard_time_begin = _hard_time;
      isInited = true;
    }

    std::uint64_t time_ns_detal = (_hard_time - hard_time_begin);
    std::uint64_t time_ns_detal_s = time_ns_detal / 100000;
    std::uint64_t time_ns_detal_ns = time_ns_detal % 100000;
    double time_sec_double =
      rclcpp::Time(time_ns_detal_s, time_ns_detal_ns * 10000).seconds();

    return rclcpp::Time(soft_time_begin + time_sec_double);
  }

  inline bool is_overflow(std::uint64_t now, std::uint64_t pre) {
    return (now < pre) && ((pre - now) > (unit_hard_time_ / 2));
  }

  rclcpp::Time checkUpTimeStamp(std::uint64_t _hard_time, const ImageType &type) {
    static std::map<ImageType, std::uint64_t> hard_time_now;
    static std::map<ImageType, std::uint64_t> image_acc;

    if (is_overflow(_hard_time, hard_time_now[type])) {
      image_acc[type]++;
    }

    hard_time_now[type] = _hard_time;

    return hardTimeToSoftTime(image_acc[type] * unit_hard_time_ + _hard_time);
  }

  rclcpp::Time checkUpImuTimeStamp(std::uint64_t _hard_time) {
    static std::uint64_t hard_time_now;
    static std::uint64_t imu_acc;

    if (is_overflow(_hard_time, hard_time_now)) {
      imu_acc++;
    }

    hard_time_now = _hard_time;

    return hardTimeToSoftTime(imu_acc * unit_hard_time_ + _hard_time);
  }

  ImuData ProcImuAssembly(const ImuData& data) const {
    ImuData res = data;
    if (nullptr == motion_intrinsics_) {
      return res;
    }
    double dst[3][3] = {0};
    if (data.flag == 1) {
      matrix_3x3(motion_intrinsics_->accel.scale,
          motion_intrinsics_->accel.assembly, dst);
      double s[3][1] = {0};
      double d[3][1] = {0};
      for (int i = 0; i < 3; i++) {
        s[i][0] = data.accel[i];
      }
      matrix_3x1(dst, s, d);
      for (int i = 0; i < 3; i++) {
        res.accel[i] = d[i][0];
      }
    } else if (data.flag == 2) {
      matrix_3x3(motion_intrinsics_->gyro.scale,
          motion_intrinsics_->gyro.assembly, dst);
      double s[3][1] = {0};
      double d[3][1] = {0};
      for (int i = 0; i < 3; i++) {
        s[i][0] = data.gyro[i];
      }
      matrix_3x1(dst, s, d);
      for (int i = 0; i < 3; i++) {
        res.gyro[i] = d[i][0];
      }
    } else if (res.flag == 11) {
      res.accel[0] = data.accel[0];
      res.accel[1] = data.accel[1];
      res.accel[2] = data.accel[2];
      res.gyro[0] = data.gyro[0];
      res.gyro[1] = data.gyro[1];
      res.gyro[2] = data.gyro[2];
    }
    return res;
  }

  ImuData ProcImuTempDrift(const ImuData& data) const {
    ImuData res = data;
    if (nullptr == motion_intrinsics_) {
      return res;
    }
    double temp = res.temperature;
    if (res.flag == 1) {
      res.accel[0] -= motion_intrinsics_->accel.x[1] * temp
          + motion_intrinsics_->accel.x[0];
      res.accel[1] -= motion_intrinsics_->accel.y[1] * temp
          + motion_intrinsics_->accel.y[0];
      res.accel[2] -= motion_intrinsics_->accel.z[1] * temp
          + motion_intrinsics_->accel.z[0];
    } else if (res.flag == 2) {
      res.gyro[0] -= motion_intrinsics_->gyro.x[1] * temp
          + motion_intrinsics_->gyro.x[0];
      res.gyro[1] -= motion_intrinsics_->gyro.y[1] * temp
          + motion_intrinsics_->gyro.y[0];
      res.gyro[2] -= motion_intrinsics_->gyro.z[1] * temp
          + motion_intrinsics_->gyro.z[0];
    } else if (res.flag == 11) {
      res.accel[0] -= motion_intrinsics_->accel.x[1] * temp
          + motion_intrinsics_->accel.x[0];
      res.accel[1] -= motion_intrinsics_->accel.y[1] * temp
          + motion_intrinsics_->accel.y[0];
      res.accel[2] -= motion_intrinsics_->accel.z[1] * temp
          + motion_intrinsics_->accel.z[0];
      res.gyro[0] -= motion_intrinsics_->gyro.x[1] * temp
          + motion_intrinsics_->gyro.x[0];
      res.gyro[1] -= motion_intrinsics_->gyro.y[1] * temp
          + motion_intrinsics_->gyro.y[0];
      res.gyro[2] -= motion_intrinsics_->gyro.z[1] * temp
          + motion_intrinsics_->gyro.z[0];
    }
    return res;
  }

  void publishMesh() {
    mesh_msg_.header.frame_id = temp_frame_id_;
    mesh_msg_.header.stamp = now();
    mesh_msg_.type = visualization_msgs::msg::Marker::MESH_RESOURCE;

    tf2::Quaternion q;
    q.setRPY(M_PI / 2, 0.0, M_PI);
    mesh_msg_.pose.orientation = tf2::toMsg(q);

    mesh_msg_.pose.position.x = 0;
    mesh_msg_.pose.position.y = 0;
    mesh_msg_.pose.position.z = 0;

    mesh_msg_.scale.x = 0.003;
    mesh_msg_.scale.y = 0.003;
    mesh_msg_.scale.z = 0.003;

    mesh_msg_.action = visualization_msgs::msg::Marker::ADD;
    mesh_msg_.color.a = 0.5;
    mesh_msg_.color.r = 1.0;
    mesh_msg_.color.g = 1.0;
    mesh_msg_.color.b = 1.0;

    if (!mesh_msg_.mesh_resource.empty()) {
      pub_mesh_->publish(mesh_msg_);
    }
  }

  void getParams(
      const std::shared_ptr<mynteye_wrapper_d::srv::GetParams::Request> req,
      std::shared_ptr<mynteye_wrapper_d::srv::GetParams::Response> res) {
    using Request = mynteye_wrapper_d::srv::GetParams::Request;
    bool in_ok_1, in_ok_2;
    switch (req->key) {
      case Request::IMG_INTRINSICS: {
        bool in_ok;
        auto&& in_vga = mynteye_->GetStreamIntrinsics(StreamMode::STREAM_1280x480, &in_ok_1);
        auto&& in_hd = mynteye_->GetStreamIntrinsics(StreamMode::STREAM_2560x720, &in_ok_2);
        if (params_.stream_mode == StreamMode::STREAM_1280x480 && in_ok_1) {
          Config intrinsics {
            {"calib_model", "pinhole"},
            {"left", {
              {"width", in_vga.left.width},
              {"height", in_vga.left.height},
              {"fx", in_vga.left.fx},
              {"fy", in_vga.left.fy},
              {"cx", in_vga.left.cx},
              {"cy", in_vga.left.cy},
              {"coeffs", Config::array(
                  {in_vga.left.coeffs[0], in_vga.left.coeffs[1],
                  in_vga.left.coeffs[2], in_vga.left.coeffs[3],
                  in_vga.left.coeffs[4]})},
              {"p", Config::array(
                  {in_vga.left.p[0], in_vga.left.p[1], in_vga.left.p[2],
                  in_vga.left.p[3], in_vga.left.p[4], in_vga.left.p[5],
                  in_vga.left.p[6], in_vga.left.p[7], in_vga.left.p[8],
                  in_vga.left.p[9], in_vga.left.p[10], in_vga.left.p[11]})}
            }},
            {"right", {
              {"width", in_vga.right.width},
              {"height", in_vga.right.height},
              {"fx", in_vga.right.fx},
              {"fy", in_vga.right.fy},
              {"cx", in_vga.right.cx},
              {"cy", in_vga.right.cy},
              {"coeffs", Config::array(
                  {in_vga.right.coeffs[0], in_vga.right.coeffs[1],
                  in_vga.right.coeffs[2], in_vga.right.coeffs[3],
                  in_vga.right.coeffs[4]})},
              {"p", Config::array(
                  {in_vga.right.p[0], in_vga.right.p[1], in_vga.right.p[2],
                  in_vga.right.p[3], in_vga.right.p[4], in_vga.right.p[5],
                  in_vga.right.p[6], in_vga.right.p[7], in_vga.right.p[8],
                  in_vga.right.p[9], in_vga.right.p[10], in_vga.right.p[11]})}
            }}
          };
          res->value = dump_string(intrinsics, JSON);
        } else if (params_.stream_mode == StreamMode::STREAM_2560x720 && in_ok_2) {
          Config intrinsics {
            {"calib_model", "pinhole"},
            {"left", {
              {"width", in_hd.left.width},
              {"height", in_hd.left.height},
              {"fx", in_hd.left.fx},
              {"fy", in_hd.left.fy},
              {"cx", in_hd.left.cx},
              {"cy", in_hd.left.cy},
              {"coeffs", Config::array(
                  {in_hd.left.coeffs[0], in_hd.left.coeffs[1],
                  in_hd.left.coeffs[2], in_hd.left.coeffs[3],
                  in_hd.left.coeffs[4]})},
              {"p", Config::array(
                  {in_hd.left.p[0], in_hd.left.p[1], in_hd.left.p[2],
                  in_hd.left.p[3], in_hd.left.p[4], in_hd.left.p[5],
                  in_hd.left.p[6], in_hd.left.p[7], in_hd.left.p[8],
                  in_hd.left.p[9], in_hd.left.p[10], in_hd.left.p[11]})}
            }},
            {"right", {
              {"width", in_hd.right.width},
              {"height", in_hd.right.height},
              {"fx", in_hd.right.fx},
              {"fy", in_hd.right.fy},
              {"cx", in_hd.right.cx},
              {"cy", in_hd.right.cy},
              {"coeffs", Config::array(
                  {in_hd.right.coeffs[0], in_hd.right.coeffs[1],
                  in_hd.right.coeffs[2], in_hd.right.coeffs[3],
                  in_hd.right.coeffs[4]})},
              {"p", Config::array(
                  {in_hd.right.p[0], in_hd.right.p[1], in_hd.right.p[2],
                  in_hd.right.p[3], in_hd.right.p[4], in_hd.right.p[5],
                  in_hd.right.p[6], in_hd.right.p[7], in_hd.right.p[8],
                  in_hd.right.p[9], in_hd.right.p[10], in_hd.right.p[11]})}
            }}
          };
          res->value = dump_string(intrinsics, JSON);
        } else {
          res->value = "null";
        }
      }
      break;
      case Request::IMG_EXTRINSICS_RTOL: {
        bool ex_ok_1, ex_ok_2;
        auto vga_extrinsics = mynteye_->GetStreamExtrinsics(StreamMode::STREAM_1280x480, &ex_ok_1);
        auto hd_extrinsics = mynteye_->GetStreamExtrinsics(StreamMode::STREAM_2560x720, &ex_ok_2);
        if (params_.stream_mode == StreamMode::STREAM_1280x480 && ex_ok_1) {
          Config extrinsics{
            {"rotation", Config::array({vga_extrinsics.rotation[0][0], vga_extrinsics.rotation[0][1], vga_extrinsics.rotation[0][2],
                                        vga_extrinsics.rotation[1][0], vga_extrinsics.rotation[1][1], vga_extrinsics.rotation[1][2],
                                        vga_extrinsics.rotation[2][0], vga_extrinsics.rotation[2][1], vga_extrinsics.rotation[2][2]})},
            {"translation", Config::array({vga_extrinsics.translation[0], vga_extrinsics.translation[1], vga_extrinsics.translation[2]})}
          };
          res->value = dump_string(extrinsics, configuru::JSON);
        } else if (params_.stream_mode == StreamMode::STREAM_2560x720 && ex_ok_2) {
          Config extrinsics{
            {"rotation", Config::array({hd_extrinsics.rotation[0][0], hd_extrinsics.rotation[0][1], hd_extrinsics.rotation[0][2],
                                        hd_extrinsics.rotation[1][0], hd_extrinsics.rotation[1][1], hd_extrinsics.rotation[1][2],
                                        hd_extrinsics.rotation[2][0], hd_extrinsics.rotation[2][1], hd_extrinsics.rotation[2][2]})},
            {"translation", Config::array({hd_extrinsics.translation[0], hd_extrinsics.translation[1], hd_extrinsics.translation[2]})}
          };
          res->value = dump_string(extrinsics, configuru::JSON);
        } else {
          res->value = "null";
        }
      }
      break;
      case Request::IMU_INTRINSICS: {
        bool is_ok;
        auto intri = mynteye_->GetMotionIntrinsics(&is_ok);
        if (is_ok) {
          Config intrinsics {
            {"accel", {
              {"scale", Config::array({ intri.accel.scale[0][0], intri.accel.scale[0][1], intri.accel.scale[0][2],
                                        intri.accel.scale[1][0], intri.accel.scale[1][1], intri.accel.scale[1][2],
                                        intri.accel.scale[2][0], intri.accel.scale[2][1], intri.accel.scale[2][2]})},
              {"assembly", Config::array({ intri.accel.assembly[0][0], intri.accel.assembly[0][1], intri.accel.assembly[0][2],
                                            intri.accel.assembly[1][0], intri.accel.assembly[1][1], intri.accel.assembly[1][2],
                                            intri.accel.assembly[2][0], intri.accel.assembly[2][1], intri.accel.assembly[2][2]})},
              {"drift", Config::array({ intri.accel.drift[0], intri.accel.drift[1], intri.accel.drift[2]})},
              {"noise", Config::array({ intri.accel.noise[0], intri.accel.noise[1], intri.accel.noise[2]})},
              {"bias", Config::array({ intri.accel.bias[0], intri.accel.bias[1], intri.accel.bias[2]})},
              {"x", Config::array({ intri.accel.x[0], intri.accel.x[1]})},
              {"y", Config::array({ intri.accel.y[0], intri.accel.y[1]})},
              {"z", Config::array({ intri.accel.z[0], intri.accel.z[1]})}
            }},
            {"gyro", {
              {"scale", Config::array({ intri.gyro.scale[0][0], intri.gyro.scale[0][1], intri.gyro.scale[0][2],
                                        intri.gyro.scale[1][0], intri.gyro.scale[1][1], intri.gyro.scale[1][2],
                                        intri.gyro.scale[2][0], intri.gyro.scale[2][1], intri.gyro.scale[2][2]})},
              {"assembly", Config::array({ intri.gyro.assembly[0][0], intri.gyro.assembly[0][1], intri.gyro.assembly[0][2],
                                            intri.gyro.assembly[1][0], intri.gyro.assembly[1][1], intri.gyro.assembly[1][2],
                                            intri.gyro.assembly[2][0], intri.gyro.assembly[2][1], intri.gyro.assembly[2][2]})},
              {"drift", Config::array({ intri.gyro.drift[0], intri.gyro.drift[1], intri.gyro.drift[2]})},
              {"noise", Config::array({ intri.gyro.noise[0], intri.gyro.noise[1], intri.gyro.noise[2]})},
              {"bias", Config::array({ intri.gyro.bias[0], intri.gyro.bias[1], intri.gyro.bias[2]})},
              {"x", Config::array({ intri.gyro.x[0], intri.gyro.x[1]})},
              {"y", Config::array({ intri.gyro.y[0], intri.gyro.y[1]})},
              {"z", Config::array({ intri.gyro.z[0], intri.gyro.z[1]})}
            }}
          };
          res->value = dump_string(intrinsics, JSON);
        } else {
          res->value = "null";
        }
      }
      break;
      case Request::IMU_EXTRINSICS: {
        bool is_ok;
        auto extri = mynteye_->GetMotionExtrinsics(&is_ok);
        if (is_ok) {
          Config extrinsics{
            {"rotation", Config::array({extri.rotation[0][0], extri.rotation[0][1], extri.rotation[0][2],
                                        extri.rotation[1][0], extri.rotation[1][1], extri.rotation[1][2],
                                        extri.rotation[2][0], extri.rotation[2][1], extri.rotation[2][2]})},
            {"translation", Config::array({extri.translation[0], extri.translation[1], extri.translation[2]})}
          };
          res->value = dump_string(extrinsics, configuru::JSON);
        } else {
          res->value = "null";
        }
      }
      break;
      default:
        res->value = "null";
      break;
    }
  }

  int skip_tag_;
  int skip_tmp_left_tag_;
  int skip_tmp_right_tag_;
  Version spec_version_;

  std::mutex mutex_sub_result_;
  std::mutex mutex_color_;

  image_transport::Publisher pub_left_mono_;
  image_transport::CameraPublisher pub_left_color_;
  image_transport::Publisher pub_right_mono_;
  image_transport::CameraPublisher pub_right_color_;
  image_transport::CameraPublisher pub_depth_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr pub_points_;
  rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr pub_imu_;
  rclcpp::Publisher<mynteye_wrapper_d::msg::Temp>::SharedPtr pub_temp_;
  rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr pub_imu_processed_;
  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr pub_mesh_;

  visualization_msgs::msg::Marker mesh_msg_;
  rclcpp::Service<mynteye_wrapper_d::srv::GetParams>::SharedPtr get_params_service_;
  rclcpp::TimerBase::SharedPtr timer_;

  sensor_msgs::msg::CameraInfo::SharedPtr left_info_ptr_;
  sensor_msgs::msg::CameraInfo::SharedPtr right_info_ptr_;
  sensor_msgs::msg::CameraInfo::SharedPtr depth_info_ptr_;

  int dev_index_;
  int framerate_;
  int dev_mode_;
  int color_mode_;
  int depth_mode_;
  int stream_mode_;
  int color_stream_format_;
  int depth_stream_format_;
  bool state_ae_;
  bool state_awb_;
  int ir_intensity_;
  bool ir_depth_only_;
  int depth_type_;
  bool imu_timestamp_align_;
  bool enable_imu_on_start_;
  bool enable_depth_on_start_;
  bool depth_stream_available_;

  std::int32_t points_frequency_;
  double points_factor_;
  double gravity_;

  std::string base_frame_id_;
  std::string left_mono_frame_id_;
  std::string left_color_frame_id_;
  std::string right_mono_frame_id_;
  std::string right_color_frame_id_;
  std::string depth_frame_id_;
  std::string points_frame_id_;
  std::string imu_frame_id_;
  std::string temp_frame_id_;
  std::string imu_frame_processed_id_;

  std::string left_mono_topic_;
  std::string left_color_topic_;
  std::string right_mono_topic_;
  std::string right_color_topic_;
  std::string depth_topic_;
  std::string points_topic_;
  std::string imu_topic_;
  std::string temp_topic_;
  std::string imu_processed_topic_;
  std::string mesh_file_;

  OpenParams params_;
  std::unique_ptr<Camera> mynteye_;
  std::unique_ptr<PointCloudGenerator> pointcloud_generator_;

  std::shared_ptr<MotionIntrinsics> motion_intrinsics_;
  bool motion_intrinsics_enabled_;

  std::shared_ptr<ImuData> imu_accel_;
  std::shared_ptr<ImuData> imu_gyro_;

  cv::Mat points_color_;
  cv::Mat points_depth_;

  struct SubResult {
    bool left_mono;
    bool left_color;
    bool right_mono;
    bool right_color;
    bool depth;
    bool points;
    bool imu;
    bool temp;
    bool imu_processed;
    bool left;
    bool right;
  } sub_result_{};

  std::uint64_t unit_hard_time_ = 4294900000;
};

MYNTEYE_END_NAMESPACE

int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<MYNTEYE_NAMESPACE::MYNTEYEWrapperNode>();
  node->setup();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

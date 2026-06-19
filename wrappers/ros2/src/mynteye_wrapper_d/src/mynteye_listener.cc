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
#include <image_transport/image_transport.hpp>
#include <cv_bridge/cv_bridge.h>
#include <sensor_msgs/image_encodings.hpp>
#include <mynteye_wrapper_d/srv/get_params.hpp>

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>

#define CONFIGURU_IMPLEMENTATION 1
#include "configuru.hpp"
using namespace configuru;  // NOLINT

namespace enc = sensor_msgs::image_encodings;

class MYNTEYEListener : public rclcpp::Node {
 public:
  MYNTEYEListener()
  : Node("mynteye_listener_d"),
    color_count_(0) {
    image_transport::ImageTransport it(shared_from_this());
    color_sub_ = it.subscribe("mynteye/left/image_color", 1,
        std::bind(&MYNTEYEListener::colorCallback, this, std::placeholders::_1));
    depth_sub_ = it.subscribe("mynteye/depth/image_raw", 1,
        std::bind(&MYNTEYEListener::depthCallback, this, std::placeholders::_1));

    std::string img_intri = getCameraCalibInfo(0u);
    std::string img_extri = getCameraCalibInfo(1u);
    std::string imu_intri = getCameraCalibInfo(2u);
    std::string imu_extri = getCameraCalibInfo(3u);

    auto img_intri_info = parse_string(img_intri.c_str(), JSON, "log");
    auto img_extri_info = parse_string(img_extri.c_str(), JSON, "log");
    auto imu_intri_info = parse_string(imu_intri.c_str(), JSON, "log");
    auto imu_extri_info = parse_string(imu_extri.c_str(), JSON, "log");
    RCLCPP_INFO(get_logger(), "IMG_INTRINSICS: %s", dump_string(img_intri_info, JSON).c_str());
    RCLCPP_INFO(get_logger(), "IMG_EXTRINSICS_RTOL: %s", dump_string(img_extri_info, JSON).c_str());
    RCLCPP_INFO(get_logger(), "IMU_INTRINSICS: %s", dump_string(imu_intri_info, JSON).c_str());
    RCLCPP_INFO(get_logger(), "IMU_EXTRINSICS: %s", dump_string(imu_extri_info, JSON).c_str());

    cv::namedWindow("color", cv::WINDOW_AUTOSIZE);
    cv::namedWindow("depth", cv::WINDOW_AUTOSIZE);
  }

  ~MYNTEYEListener() override {
    cv::destroyAllWindows();
  }

  std::string getCameraCalibInfo(unsigned int type_) {
    auto client = create_client<mynteye_wrapper_d::srv::GetParams>(
        "/mynteye_wrapper_d/get_params");
    if (!client->wait_for_service(std::chrono::seconds(5))) {
      RCLCPP_ERROR(get_logger(),
          "Failed to call service GetParams, make sure mynteye_wrapper_d_node is running");
      return "null";
    }
    auto request = std::make_shared<mynteye_wrapper_d::srv::GetParams::Request>();
    request->key = type_;
    auto future = client->async_send_request(request);
    if (rclcpp::spin_until_future_complete(shared_from_this(), future) !=
        rclcpp::FutureReturnCode::SUCCESS) {
      RCLCPP_ERROR(get_logger(), "GetParams service call failed");
      return "null";
    }
    return future.get()->value;
  }

  void colorCallback(const sensor_msgs::msg::Image::ConstSharedPtr& msg) {
    cv_bridge::CvImageConstPtr cv_ptr;
    try {
      cv_ptr = cv_bridge::toCvShare(msg, enc::BGR8);
    } catch (cv_bridge::Exception& e) {
      RCLCPP_ERROR(get_logger(), "cv_bridge exception: %s", e.what());
      return;
    }
    ++color_count_;
    cv::imshow("color", cv_ptr->image);
    cv::waitKey(3);
  }

  void depthCallback(const sensor_msgs::msg::Image::ConstSharedPtr& msg) {
    cv_bridge::CvImageConstPtr cv_ptr;
    try {
      if (enc::isColor(msg->encoding)) {
        cv_ptr = cv_bridge::toCvShare(msg, enc::BGR8);
      } else if (msg->encoding == enc::MONO16) {
        cv_ptr = cv_bridge::toCvShare(msg, enc::MONO16);
      } else {
        cv_ptr = cv_bridge::toCvShare(msg, enc::MONO8);
      }
    } catch (cv_bridge::Exception& e) {
      RCLCPP_ERROR(get_logger(), "cv_bridge exception: %s", e.what());
      return;
    }
    cv::imshow("depth", cv_ptr->image);
    cv::waitKey(3);
  }

  std::uint64_t colorCount() const {
    return color_count_;
  }

 private:
  image_transport::Subscriber color_sub_;
  image_transport::Subscriber depth_sub_;
  std::uint64_t color_count_;
};

int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<MYNTEYEListener>();
  double time_beg = node->now().seconds();
  rclcpp::spin(node);
  double time_end = node->now().seconds();

  double elapsed = time_end - time_beg;
  RCLCPP_INFO(node->get_logger(), "time beg: %.3f s", time_beg);
  RCLCPP_INFO(node->get_logger(), "time end: %.3f s", time_end);
  RCLCPP_INFO(node->get_logger(), "time cost: %.3f s", elapsed);
  RCLCPP_INFO(node->get_logger(), "color count: %lu, %.2f fps",
      node->colorCount(), node->colorCount() / elapsed);

  rclcpp::shutdown();
  return 0;
}

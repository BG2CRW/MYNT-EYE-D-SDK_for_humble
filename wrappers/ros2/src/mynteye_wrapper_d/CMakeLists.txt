cmake_minimum_required(VERSION 3.8)
project(mynteye_wrapper_d)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs highgui)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Temp.msg"
  "srv/GetParams.srv"
  DEPENDENCIES std_msgs
)

get_filename_component(SDK_DIR "${PROJECT_SOURCE_DIR}/../../../.." ABSOLUTE)
list(APPEND CMAKE_PREFIX_PATH ${SDK_DIR}/_install/lib/cmake)
find_package(mynteyed REQUIRED)

add_definitions(-DWITH_OPENCV)

include_directories(
  ${SDK_DIR}/include
  ${SDK_DIR}/_install/include
  ${OpenCV_INCLUDE_DIRS}
)

add_library(mynteye_wrapper_d_lib SHARED
  src/pointcloud_generator.cc
)
target_include_directories(mynteye_wrapper_d_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
  $<INSTALL_INTERFACE:include>
)
ament_target_dependencies(mynteye_wrapper_d_lib
  rclcpp
  sensor_msgs
)
target_link_libraries(mynteye_wrapper_d_lib
  opencv_core opencv_imgproc
)
set_target_properties(mynteye_wrapper_d_lib PROPERTIES
  BUILD_RPATH "${SDK_DIR}/_install/lib;${SDK_DIR}/_install/lib/3rdparty;${SDK_DIR}/_output/lib/3rdparty"
  INSTALL_RPATH "${SDK_DIR}/_install/lib;${SDK_DIR}/_install/lib/3rdparty"
)

add_executable(mynteye_wrapper_d_node src/mynteye_wrapper_d_node.cc)
target_include_directories(mynteye_wrapper_d_node PRIVATE src)
ament_target_dependencies(mynteye_wrapper_d_node
  rclcpp
  cv_bridge
  image_transport
  sensor_msgs
  std_msgs
  visualization_msgs
  geometry_msgs
  tf2
  tf2_geometry_msgs
)
target_link_libraries(mynteye_wrapper_d_node
  mynteye_wrapper_d_lib
  opencv_core opencv_imgproc opencv_imgcodecs opencv_highgui
  mynteye_depth
)
rosidl_get_typesupport_target(cpp_typesupport_target
  ${PROJECT_NAME} "rosidl_typesupport_cpp")
target_link_libraries(mynteye_wrapper_d_node "${cpp_typesupport_target}")
set_target_properties(mynteye_wrapper_d_node PROPERTIES
  BUILD_RPATH "${SDK_DIR}/_install/lib;${SDK_DIR}/_install/lib/3rdparty;${SDK_DIR}/_output/lib/3rdparty"
  INSTALL_RPATH "${SDK_DIR}/_install/lib;${SDK_DIR}/_install/lib/3rdparty"
)

add_executable(mynteye_listener_d src/mynteye_listener.cc)
target_include_directories(mynteye_listener_d PRIVATE src)
ament_target_dependencies(mynteye_listener_d
  rclcpp
  cv_bridge
  image_transport
  sensor_msgs
)
target_link_libraries(mynteye_listener_d
  opencv_core opencv_imgproc opencv_imgcodecs opencv_highgui
  mynteye_depth
)
target_link_libraries(mynteye_listener_d "${cpp_typesupport_target}")

install(TARGETS
  mynteye_wrapper_d_lib
  mynteye_wrapper_d_node
  mynteye_listener_d
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch rviz mesh config
  DESTINATION share/${PROJECT_NAME}
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()

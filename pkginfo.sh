#!/usr/bin/env bash

echo "OpenCV_VERSION=4.5.4"
echo "OpenCV_VERSION_MAJOR=4"
echo "OpenCV_VERSION_MINOR=5"
echo "OpenCV_VERSION_PATCH=4"
echo "OpenCV_VERSION_STATUS="


contains() {
    [ `echo $1 | grep -c "$2"` -gt 0 ]
}

if contains "/usr/include/opencv4" "/ros/"; then
    ROS_VERSION=$(rosversion -d)
    echo "OpenCV_VERSION=ros-$ROS_VERSION"
fi

exit 0

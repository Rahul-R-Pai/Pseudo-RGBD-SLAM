#pragma once

#include <string>
#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <image_transport/image_transport.hpp>
#include <opencv2/opencv.hpp>
#include <cv_bridge/cv_bridge.hpp>


class RGBCameraNode : public rclcpp::Node
{
    public:
        RGBCameraNode();
    
    private:
        void defineParams();
        void loadParams();
        bool openCamera();
        void captureAndPublish();

        image_transport::Publisher image_pub_;
        rclcpp::TimerBase::SharedPtr timer_;
        cv::VideoCapture camera_;

        std::string camera_type_;
        int camera_id_;
        std::string camera_url_;
        int fps_;
        std::string frame_id_;
        std::string topic_name_;
};
#include "pseudo_rgbd/rgb_camera_node.hpp"

RGBCameraNode::RGBCameraNode():Node("rgb_camera_publisher")
{
    defineParams();
    loadParams();

    if(!openCamera())
    {
        RCLCPP_FATAL(get_logger(), "Unable to open camera");
        rclcpp::shutdown();
        return;
    }

    image_pub_ = image_transport::create_publisher(this, topic_name_);

    auto period = std::chrono::milliseconds(1000/fps_);

    timer_ = create_wall_timer(period, std::bind(&RGBCameraNode::captureAndPublish, this));

    RCLCPP_INFO(get_logger(), "Camera node started");
}

void RGBCameraNode::defineParams()
{
    declare_parameter<std::string>("camera_type", "");
    declare_parameter<int>("camera_id", -1);
    declare_parameter<std::string>("camera_url", "");
    declare_parameter<int>("fps", -1);
    declare_parameter<std::string>("frame_id", "");
    declare_parameter<std::string>("topic_name", "");
}

void RGBCameraNode::loadParams()
{
    camera_type_ = get_parameter("camera_type").as_string();
    camera_id_ = get_parameter("camera_id").as_int();
    camera_url_ = get_parameter("camera_url").as_string();
    fps_ = get_parameter("fps").as_int();
    frame_id_ = get_parameter("frame_id").as_string();
    topic_name_ = get_parameter("topic_name").as_string();
}

bool RGBCameraNode::openCamera()
{
    if(camera_type_ == "usb")
    {
        RCLCPP_INFO(get_logger(), "Opening USB camera %d", camera_id_);
        return camera_.open(camera_id_);
    }
    else if (camera_type_ == "ip")
    {
        RCLCPP_INFO(get_logger(), "Opening IP camera %s", camera_url_.c_str());
        return camera_.open(camera_url_);
    }
    RCLCPP_ERROR(get_logger(), "Invalid camera type");
    return false;
}

void RGBCameraNode::captureAndPublish()
{
    cv::Mat frame;

    if(!camera_.read(frame))
    {
        RCLCPP_WARN(get_logger(), "Failed to capture frame");
        return;
    }

    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);

    std_msgs::msg::Header header;

    header.stamp = now();

    header.frame_id = frame_id_;

    auto msg = cv_bridge::CvImage(header, "rgb8", rgb).toImageMsg();

    image_pub_.publish(msg);
}
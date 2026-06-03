#include <rclcpp/rclcpp.hpp>
#include "camera_publisher/rgb_camera_node.hpp"

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std:::make_shared<RGBCameraNode>();

    rclcpp::spin(node);

    rclcpp::shutdown();
    return 0;
}
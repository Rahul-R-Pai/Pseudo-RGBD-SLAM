cmake_minimum_required(VERSION 3.8)
project(pseudo_rgbd)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(OpenCV REQUIRED)


include_directories(
    include
)

add_executable(pseudo_rgbd
    src/main.cpp
    src/rgb_camera_node.cpp
)

ament_target_dependencies(pseudo_rgbd

    rclcpp
    sensor_msgs
    cv_bridge
    image_transport
)

target_link_libraries(pseudo_rgbd
    ${OpenCV_LIBS}
)

install(
    TARGETS
    rgb_camera_node

    DESTINATION lib/${PROJECT_NAME}
)

install(
    DIRECTORY
    config

    DESTINATION share/${PROJECT_NAME}
)

ament_package()

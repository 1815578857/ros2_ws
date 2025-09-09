cmake_minimum_required(VERSION 3.8)
project(ssr_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

# Create executable
add_executable(ssr_node src/ssr_node.cpp)
add_executable(robot_controller src/robot_controller.cpp)
add_executable(simple_robot_controller src/simple_robot_controller.cpp)
add_executable(chao_node src/chao_node.cpp)

ament_target_dependencies(ssr_node rclcpp std_msgs geometry_msgs sensor_msgs)
ament_target_dependencies(robot_controller rclcpp std_msgs geometry_msgs sensor_msgs)
ament_target_dependencies(simple_robot_controller rclcpp std_msgs geometry_msgs sensor_msgs)
ament_target_dependencies(chao_node rclcpp std_msgs geometry_msgs sensor_msgs)

# Include directories
target_include_directories(ssr_node PRIVATE include)
target_include_directories(robot_controller PRIVATE include)
target_include_directories(simple_robot_controller PRIVATE include)
target_include_directories(chao_node PRIVATE include)

# Install executable
install(TARGETS
  ssr_node
  robot_controller
  simple_robot_controller
  chao_node
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}/
)

# Install include directories
install(DIRECTORY
  include/
  DESTINATION include/
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()

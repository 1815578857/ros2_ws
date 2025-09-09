#include "ssr_cpp/ssr_cpp.hpp"
#include <chrono>

using namespace std::chrono_literals;

namespace ssr_cpp
{

SSRNode::SSRNode()
: Node("ssr_node"), count_(0)
{
    publisher_ = this->create_publisher<std_msgs::msg::String>("topic", 10);
    timer_ = this->create_wall_timer(
        500ms, std::bind(&SSRNode::timer_callback, this));
}

SSRNode::~SSRNode()
{
}

void SSRNode::timer_callback()
{
    auto message = std_msgs::msg::String();
    message.data = "Hello, world! " + std::to_string(count_++);
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
}

} // namespace ssr_cpp

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ssr_cpp::SSRNode>());
    rclcpp::shutdown();
    return 0;
}

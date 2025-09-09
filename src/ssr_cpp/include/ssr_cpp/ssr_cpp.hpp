#ifndef SSR_CPP__SSR_CPP_HPP_
#define SSR_CPP__SSR_CPP_HPP_

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

namespace ssr_cpp
{

class SSRNode : public rclcpp::Node
{
public:
    SSRNode();
    ~SSRNode();

private:
    void timer_callback();
    
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    size_t count_;
};

} // namespace ssr_cpp

#endif // SSR_CPP__SSR_CPP_HPP_

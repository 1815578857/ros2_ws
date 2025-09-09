#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <chrono>

class SimpleRobotController : public rclcpp::Node
{
public:
    SimpleRobotController() : Node("simple_robot_controller")
    {
        // 创建发布者 - 发布速度命令
        cmd_vel_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
        
        // 创建定时器 - 定期发布控制命令
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),  // 10Hz
            std::bind(&SimpleRobotController::control_loop, this));
        
        // 初始化控制参数
        linear_speed_ = 0.2;   // 线速度 m/s
        angular_speed_ = 0.3;  // 角速度 rad/s
        state_ = 0;            // 控制状态
        
        RCLCPP_INFO(this->get_logger(), "简单机器人控制器已启动");
    }

private:
    void control_loop()
    {
        auto twist = geometry_msgs::msg::Twist();
        
        // 简单的状态机控制
        switch (state_) {
            case 0:  // 直行
                twist.linear.x = linear_speed_;
                twist.angular.z = 0.0;
                RCLCPP_INFO(this->get_logger(), "状态: 直行");
                break;
                
            case 1:  // 左转
                twist.linear.x = 0.1;
                twist.angular.z = angular_speed_;
                RCLCPP_INFO(this->get_logger(), "状态: 左转");
                break;
                
            case 2:  // 右转
                twist.linear.x = 0.1;
                twist.angular.z = -angular_speed_;
                RCLCPP_INFO(this->get_logger(), "状态: 右转");
                break;
                
            case 3:  // 停止
                twist.linear.x = 0.0;
                twist.angular.z = 0.0;
                RCLCPP_INFO(this->get_logger(), "状态: 停止");
                break;
        }
        
        // 发布速度命令
        cmd_vel_publisher_->publish(twist);
        
        // 状态切换逻辑（每5秒切换一次状态）
        static auto last_time = this->now();
        auto current_time = this->now();
        if ((current_time - last_time).seconds() > 5.0) {
            state_ = (state_ + 1) % 4;  // 循环切换状态
            last_time = current_time;
        }
    }
    
    // 成员变量
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    
    double linear_speed_;
    double angular_speed_;
    int state_;  // 控制状态
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SimpleRobotController>());
    rclcpp::shutdown();
    return 0;
}

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
#include <std_msgs/msg/string.hpp>

class RobotController : public rclcpp::Node
{
public:
    RobotController() : Node("robot_controller")
    {
        // 创建发布者 - 发布速度命令
        cmd_vel_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
        
        // 创建订阅者 - 订阅激光扫描数据（用于避障）
        laser_subscriber_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
            "/scan", 10, 
            std::bind(&RobotController::laser_callback, this, std::placeholders::_1));
        
        // 创建定时器 - 定期发布控制命令
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),  // 10Hz
            std::bind(&RobotController::control_loop, this));
        
        // 初始化控制参数
        linear_speed_ = 0.2;   // 线速度 m/s
        angular_speed_ = 0.5;  // 角速度 rad/s
        min_distance_ = 0.5;   // 最小安全距离 m
        
        RCLCPP_INFO(this->get_logger(), "机器人控制器已启动");
    }

private:
    void laser_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
    {
        // 处理激光扫描数据，用于避障
        laser_data_ = msg;
    }
    
    void control_loop()
    {
        auto twist = geometry_msgs::msg::Twist();
        
        // 简单的控制逻辑
        if (laser_data_ == nullptr) {
            // 没有激光数据时，执行简单的圆形运动
            twist.linear.x = linear_speed_;
            twist.angular.z = angular_speed_;
        } else {
            // 有激光数据时，执行避障行为
            if (check_obstacle()) {
                // 检测到障碍物，转向
                twist.linear.x = 0.1;  // 减速
                twist.angular.z = angular_speed_;  // 转向
            } else {
                // 没有障碍物，直行
                twist.linear.x = linear_speed_;
                twist.angular.z = 0.0;
            }
        }
        
        // 发布速度命令
        cmd_vel_publisher_->publish(twist);
    }
    
    bool check_obstacle()
    {
        if (laser_data_ == nullptr) return false;
        
        // 检查前方是否有障碍物
        int center_index = laser_data_->ranges.size() / 2;
        int check_range = 20;  // 检查前方20个点的数据
        
        for (int i = center_index - check_range/2; i < center_index + check_range/2; i++) {
            if (i >= 0 && i < laser_data_->ranges.size()) {
                if (laser_data_->ranges[i] < min_distance_ && 
                    laser_data_->ranges[i] > laser_data_->range_min) {
                    return true;
                }
            }
        }
        return false;
    }
    
    // 成员变量
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr laser_subscriber_;
    rclcpp::TimerBase::SharedPtr timer_;
    
    sensor_msgs::msg::LaserScan::SharedPtr laser_data_;
    
    double linear_speed_;
    double angular_speed_;
    double min_distance_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<RobotController>());
    rclcpp::shutdown();
    return 0;
}

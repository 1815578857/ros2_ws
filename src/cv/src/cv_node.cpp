#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <sensor_msgs/image_encodings.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>

using namespace cv;

// 回调函数 - 完全对应参考图中的Cam_RGB_Callback
void Cam_RGB_Callback(const sensor_msgs::msg::Image::SharedPtr msg)
{
    cv_bridge::CvImagePtr cv_ptr;
    try
    {
        cv_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::BGR8);
    }
    catch (cv_bridge::Exception& e)
    {
        RCLCPP_ERROR(rclcpp::get_logger("cv_image_node"), "cv_bridge异常: %s", e.what());
        return;
    }
    
    Mat imgOriginal = cv_ptr->image;
    
    // 尝试显示图像（如果环境支持）
    try {
        imshow("RGB", imgOriginal);
        waitKey(1);
    } catch (const cv::Exception& e) {
        // 如果无法显示，则发布到话题供其他工具查看
        static auto publisher = rclcpp::Node::make_shared("temp_publisher")->create_publisher<sensor_msgs::msg::Image>("/cv_display_image", 10);
        
        cv_bridge::CvImage out_msg;
        out_msg.header = msg->header;
        out_msg.encoding = sensor_msgs::image_encodings::BGR8;
        out_msg.image = imgOriginal;
        publisher->publish(*out_msg.toImageMsg());
    }
}

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    
    auto node = rclcpp::Node::make_shared("cv_image_node");
    
    // 创建订阅者 - 对应参考图中的nh.subscribe
    auto rgb_sub = node->create_subscription<sensor_msgs::msg::Image>(
        "/kinect2/qhd/image_raw", 1, Cam_RGB_Callback);
    
    // 创建OpenCV窗口 - 对应参考图中的namedWindow
    try {
        namedWindow("RGB", WINDOW_AUTOSIZE);
        RCLCPP_INFO(node->get_logger(), "OpenCV窗口创建成功，可以显示视频流");
    } catch (const cv::Exception& e) {
        RCLCPP_WARN(node->get_logger(), "无法创建OpenCV窗口: %s", e.what());
        RCLCPP_INFO(node->get_logger(), "将发布图像到 /cv_display_image 话题");
    }
    
    RCLCPP_INFO(node->get_logger(), "CV图像节点已启动");
    
    // 对应参考图中的ros::spin()
    rclcpp::spin(node);
    
    rclcpp::shutdown();
    return 0;
}
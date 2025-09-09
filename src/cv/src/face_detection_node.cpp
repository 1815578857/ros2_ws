#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <sensor_msgs/image_encodings.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/objdetect/objdetect.hpp>

using namespace cv;
using namespace std;

// 全局变量 - 对应参考图中的静态变量
static CascadeClassifier face_cascade;
static Mat frame_gray;
static vector<Rect> faces;
static vector<Rect>::const_iterator face_iter;

// 回调函数 - 对应参考图中的callbackRGB
void callbackRGB(const sensor_msgs::msg::Image::SharedPtr msg)
{
    cv_bridge::CvImagePtr cv_ptr;
    try
    {
        cv_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::BGR8);
    }
    catch (cv_bridge::Exception& e)
    {
        RCLCPP_ERROR(rclcpp::get_logger("cv_face_detect"), "cv_bridge异常: %s", e.what());
        return;
    }
    
    Mat imgOriginal = cv_ptr->image;
    
    // 转换成黑白图像
    cvtColor(imgOriginal, frame_gray, COLOR_BGR2GRAY);
    equalizeHist(frame_gray, frame_gray);
    
    // 检测人脸
    face_cascade.detectMultiScale(frame_gray, faces, 1.1, 9, 0 | CASCADE_SCALE_IMAGE, Size(30, 30));
    
    // 在彩色原图中标注人脸位置
    if(faces.size() > 0)
    {
        for (face_iter = faces.begin(); face_iter != faces.end(); ++face_iter)
        {
            rectangle(imgOriginal, 
                     Point(face_iter->x, face_iter->y), 
                     Point(face_iter->x + face_iter->width, face_iter->y + face_iter->height),
                     Scalar(255, 0, 255), 2);
        }
        
        // 减少日志输出频率 - 每30帧输出一次
        static int frame_count = 0;
        frame_count++;
        if (frame_count % 30 == 0) {
            RCLCPP_INFO(rclcpp::get_logger("cv_face_detect"), "检测到 %zu 个人脸", faces.size());
        }
    }
    
    // 显示到标题为 faces 的窗口中
    try {
        imshow("faces", imgOriginal);
        waitKey(1);
    } catch (const cv::Exception& e) {
        RCLCPP_WARN(rclcpp::get_logger("cv_face_detect"), "无法显示OpenCV窗口: %s", e.what());
    }
}

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    
    auto node = rclcpp::Node::make_shared("cv_face_detect");
    
    // 创建OpenCV窗口
    try {
        namedWindow("faces", WINDOW_AUTOSIZE);
        RCLCPP_INFO(node->get_logger(), "OpenCV窗口创建成功");
    } catch (const cv::Exception& e) {
        RCLCPP_WARN(node->get_logger(), "无法创建OpenCV窗口: %s", e.what());
    }
    
    // 加载人脸检测分类器 - 使用系统默认路径
    string strLoadFile = "/usr/share/opencv4/haarcascades/haarcascade_frontalface_alt.xml";
    
    bool res = face_cascade.load(strLoadFile);
    if (res == false)
    {
        RCLCPP_ERROR(node->get_logger(), "无法加载人脸检测分类器: %s", strLoadFile.c_str());
        RCLCPP_ERROR(node->get_logger(), "请确保haarcascade_frontalface_alt.xml文件存在");
        return 0;
    }
    else
    {
        RCLCPP_INFO(node->get_logger(), "人脸检测分类器加载成功: %s", strLoadFile.c_str());
    }
    
    // 创建订阅者 - 对应参考图中的nh.subscribe
    auto rgb_sub = node->create_subscription<sensor_msgs::msg::Image>(
        "/kinect2/qhd/image_raw", 1, callbackRGB);
    
    RCLCPP_INFO(node->get_logger(), "人脸检测节点已启动");
    
    // 对应参考图中的ros::spin()
    rclcpp::spin(node);
    
    rclcpp::shutdown();
    return 0;
}

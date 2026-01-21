#include<rclcpp/rclcpp.hpp>
#include<sensor_msgs/msg/string.hpp>
#include<cvbridge/cvbbridge.hpp>
#include<opencv2.opencv.hpp>
#include<string>

class ImagePublisher : public rclcpp::Node
{
public:
  ImagePublisher() : Node("image_publisher")
  {
    declare_parameter("image_path", std::string("~/Pictures/test.jpg"));
    std::string image_path = get_parameter("image_path").as_string();
    if(image_path.substr(0,2) == "~/")
    {
      const char* home = getenv("HOME");
      if(home)
      {
        image_path = std::string(home) + image_path.substr(1);
      }
    }
    cv::Mat image = cv::imread(image_path, cv::IMREAD_COLOR);
    if(image.empty())
    {
      RCLCPP_ERROR(get_logger(), "Failed to load image at: %s", image_path.c_str());
      return;
    }
    sensor_msgs::msg::Image::SharedPtr msg = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", image).toImageMsg();
    publisher_ = create_publisher<sensor_msgs::msg::Image>("image_topic", 10);
    publisher_->publish(*msg);
    RCLCPP_INFO(get_logger(), "Published image from: %s", image_path.c_str());
  }
private:
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ImagePublisher>());
  rclcpp::shutdown();
  return 0;
}
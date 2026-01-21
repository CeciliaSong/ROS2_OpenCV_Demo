#include<rclcpp/rclcpp.hpp>
#include<sensor_msgs/msg/image.hpp>
#include<cv_bridge/cv_bridge.h>
#include<opencv2/opencv.hpp>

class ImageSubscriber : public rclcpp::Node
{
public:
  ImageSubscriber() : Node("image_subscriber")
  {
    cv::namedWindow("Received Image", cv::WINDOW_AUTOSIZE);
    cv::startWindowThread();
    subscription_ = create_subscription<sensor_msgs::msg::Image>(
      "image_topic", 10,
      std::bind(&ImageSubscriber::topic_callback, this, std::placeholders::_1)
    );
}

private:
  void topic_callback(const sensor_msgs::msg::Image::SharedPtr msg) const
  {
    cv::Mat img = cv_bridge::toCvShare(msg, "bgr8")->image;
    if(img.empty())
    {
      RCLCPP_ERROR(this->get_logger(), "Received empty image");
      return;
    }

    cv::imshow("Received Image", img);
    cv::waitKey(1);
    RCLCPP_INFO(get_logger(), "Showing image %dx%d", img.cols, img.rows);
  }
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ImageSubscriber>());
    rclcpp::shutdown();
    return 0;
}
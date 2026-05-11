#include <rclcpp/rclcpp.hpp>
#include "cypick_detection_server/detection_server_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<cypick_detection_server::DetectionServer>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

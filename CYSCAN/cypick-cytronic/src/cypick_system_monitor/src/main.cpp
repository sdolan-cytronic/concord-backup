#include <rclcpp/rclcpp.hpp>
#include "cypick_system_monitor/system_monitor_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<cypick_system_monitor::SystemMonitor>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

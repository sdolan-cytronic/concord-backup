#include <rclcpp/rclcpp.hpp>
#include <rclcpp/executors/multi_threaded_executor.hpp>
#include "cypick_robot_server/robot_server_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<cypick_robot_server::RobotServerNode>();
  RCLCPP_INFO(node->get_logger(),
              "Robot server ready: motion services + 11 dashboard (lifecycle) services");

  // Two threads is enough: one for the default group (services, timers, param
  // callback), one for the state-sub callback group that must keep running
  // while a motion service is blocked waiting on /robot_moving.
  rclcpp::executors::MultiThreadedExecutor executor(rclcpp::ExecutorOptions(), 2);
  executor.add_node(node);
  executor.spin();

  rclcpp::shutdown();
  return 0;
}

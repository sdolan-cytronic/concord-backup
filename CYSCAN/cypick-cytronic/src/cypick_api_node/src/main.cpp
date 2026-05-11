#include <rclcpp/rclcpp.hpp>
#include <rclcpp/executors/multi_threaded_executor.hpp>

#include "cypick_api_node/api_node.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<cypick_api_node::ApiNode>();

  // Multi-threaded executor on its own thread so HTTP handlers can wait for
  // service-call responses (executor dispatches the future completion).
  rclcpp::executors::MultiThreadedExecutor exec(rclcpp::ExecutorOptions(), 2);
  exec.add_node(node);
  std::thread exec_thread([&]{ exec.spin(); });

  node->serveForever();   // blocks; HTTP loop runs here

  exec.cancel();
  if (exec_thread.joinable()) exec_thread.join();
  rclcpp::shutdown();
  return 0;
}

#ifndef CYPICK_ROBOT_SERVER__DASHBOARD_CLIENT_HPP_
#define CYPICK_ROBOT_SERVER__DASHBOARD_CLIENT_HPP_

#include <mutex>
#include <string>
#include <utility>

#include <rclcpp/logger.hpp>

namespace cypick_robot_server
{

/// UR Dashboard Server client (TCP 29999).
///
/// Line-oriented protocol: one command per line, one reply per line. Used by
/// the node for cold start (power on / brake release / load / play) and
/// E-stop recovery (unlock protective stop / close safety popup) — the same
/// channel the teach pendant uses. Reconnects once on I/O error.
class DashboardClient
{
public:
  DashboardClient(std::string ip, int port, double timeout_sec,
                  rclcpp::Logger logger);
  ~DashboardClient();

  DashboardClient(const DashboardClient &) = delete;
  DashboardClient & operator=(const DashboardClient &) = delete;

  /// Send `cmd`; return (ok, reply_line). Reply is the controller's text
  /// response sans CRLF. `ok=false` indicates a transport failure after one
  /// reconnect attempt — caller should surface the message verbatim.
  std::pair<bool, std::string> send(const std::string & cmd);

  /// Close the socket. Safe to call even if already closed.
  void close();

private:
  bool connect_locked();
  bool read_line_locked(std::string & out);

  std::string   ip_;
  int           port_;
  double        timeout_sec_;
  rclcpp::Logger logger_;
  int           sock_ = -1;
  std::mutex    mutex_;
};

}  // namespace cypick_robot_server

#endif  // CYPICK_ROBOT_SERVER__DASHBOARD_CLIENT_HPP_

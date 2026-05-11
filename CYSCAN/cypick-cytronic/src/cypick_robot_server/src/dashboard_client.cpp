#include "cypick_robot_server/dashboard_client.hpp"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <rclcpp/logging.hpp>

namespace cypick_robot_server
{

DashboardClient::DashboardClient(
    std::string ip, int port, double timeout_sec, rclcpp::Logger logger)
: ip_(std::move(ip)),
  port_(port),
  timeout_sec_(timeout_sec),
  logger_(logger)
{}

DashboardClient::~DashboardClient()
{
  close();
}

void DashboardClient::close()
{
  std::lock_guard<std::mutex> lk(mutex_);
  if (sock_ >= 0) {
    ::close(sock_);
    sock_ = -1;
  }
}

bool DashboardClient::connect_locked()
{
  if (sock_ >= 0) {
    ::close(sock_);
    sock_ = -1;
  }

  int fd = ::socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    RCLCPP_ERROR(logger_, "Dashboard socket() failed: %s", std::strerror(errno));
    return false;
  }

  struct timeval tv{};
  tv.tv_sec  = static_cast<long>(timeout_sec_);
  tv.tv_usec = static_cast<long>((timeout_sec_ - tv.tv_sec) * 1e6);
  ::setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
  ::setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

  struct sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port   = htons(static_cast<uint16_t>(port_));
  if (::inet_pton(AF_INET, ip_.c_str(), &addr.sin_addr) <= 0) {
    RCLCPP_ERROR(logger_, "Dashboard: invalid IP %s", ip_.c_str());
    ::close(fd);
    return false;
  }

  if (::connect(fd, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) < 0) {
    RCLCPP_ERROR(logger_, "Dashboard connect %s:%d failed: %s",
                 ip_.c_str(), port_, std::strerror(errno));
    ::close(fd);
    return false;
  }

  sock_ = fd;

  // Consume welcome banner (single line). We don't care what it says, only
  // that reading it drains the greeting so the next send/recv pair lines up.
  // If the banner read times out (controller still booting), the socket is
  // desynced; bail so the caller's retry can try again with a fresh socket.
  std::string banner;
  if (!read_line_locked(banner)) {
    RCLCPP_WARN(logger_, "Dashboard banner read failed: %s",
                std::strerror(errno));
    ::close(sock_);
    sock_ = -1;
    return false;
  }
  return true;
}

bool DashboardClient::read_line_locked(std::string & out)
{
  out.clear();
  char ch;
  while (true) {
    ssize_t n = ::recv(sock_, &ch, 1, 0);
    if (n <= 0) {
      return false;
    }
    if (ch == '\n') {
      return true;
    }
    if (ch != '\r') {
      out.push_back(ch);
    }
  }
}

std::pair<bool, std::string> DashboardClient::send(const std::string & cmd)
{
  std::lock_guard<std::mutex> lk(mutex_);

  for (int attempt = 0; attempt < 2; ++attempt) {
    if (sock_ < 0 && !connect_locked()) {
      return {false, "dashboard not connected"};
    }

    const std::string line = cmd + "\n";
    ssize_t sent = ::send(sock_, line.data(), line.size(), MSG_NOSIGNAL);
    if (sent != static_cast<ssize_t>(line.size())) {
      RCLCPP_WARN(logger_, "Dashboard send \"%s\" failed: %s",
                  cmd.c_str(), std::strerror(errno));
      ::close(sock_);
      sock_ = -1;
      continue;
    }

    std::string reply;
    if (!read_line_locked(reply)) {
      RCLCPP_WARN(logger_, "Dashboard recv after \"%s\" failed: %s",
                  cmd.c_str(), std::strerror(errno));
      ::close(sock_);
      sock_ = -1;
      continue;
    }

    return {true, reply};
  }

  return {false, "dashboard send failed after reconnect"};
}

}  // namespace cypick_robot_server

#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

#include <atomic>
#include <algorithm>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/string.hpp"

class BinPresentNode : public rclcpp::Node
{
public:
  BinPresentNode() : Node("opta_bin_present_node")
  {
    declare_parameter<std::string>("port", "/dev/arduino_opta");
    declare_parameter<int>("baud", 115200);
    port_ = get_parameter("port").as_string();
    baud_ = get_parameter("baud").as_int();

    pub_ = create_publisher<std_msgs::msg::Bool>("bin_present", 10);

    sub_state_ = create_subscription<std_msgs::msg::String>(
      "andon/state", 10,
      [this](const std_msgs::msg::String::SharedPtr msg) { on_state(msg); });

    timer_ = create_wall_timer(
      std::chrono::milliseconds(100),
      [this]() { tick(); });

    reader_thread_ = std::thread([this]() { read_loop(); });
  }

  ~BinPresentNode() override
  {
    running_ = false;
    if (reader_thread_.joinable()) reader_thread_.join();
    close_port();
  }

private:
  void read_loop()
  {
    while (running_) {
      int fd = open_port();
      if (fd < 0) {
        RCLCPP_WARN(get_logger(), "Cannot open %s, retrying...", port_.c_str());
        std::this_thread::sleep_for(std::chrono::seconds(2));
        continue;
      }
      RCLCPP_INFO(get_logger(), "Connected to %s", port_.c_str());

      char buf[256];
      std::string line;
      while (running_) {
        ssize_t n = ::read(fd, buf, sizeof(buf) - 1);
        if (n <= 0) break;
        buf[n] = '\0';
        for (ssize_t i = 0; i < n; ++i) {
          if (buf[i] == '\n' || buf[i] == '\r') {
            auto trimmed = trim(line);
            if (trimmed == "0" || trimmed == "1") {
              std::lock_guard<std::mutex> lk(mu_);
              latest_ = (trimmed == "1");
              has_value_ = true;
            }
            line.clear();
          } else {
            line += buf[i];
          }
        }
      }

      close_port();
      if (running_) {
        RCLCPP_WARN(get_logger(), "Serial disconnected, retrying...");
        std::this_thread::sleep_for(std::chrono::seconds(2));
      }
    }
  }

  int open_port()
  {
    int fd = ::open(port_.c_str(), O_RDWR | O_NOCTTY);
    if (fd < 0) return -1;

    struct termios tty{};
    tcgetattr(fd, &tty);
    cfmakeraw(&tty);

    speed_t speed = B115200;
    if (baud_ == 9600) speed = B9600;
    else if (baud_ == 19200) speed = B19200;
    else if (baud_ == 38400) speed = B38400;
    else if (baud_ == 57600) speed = B57600;
    cfsetispeed(&tty, speed);
    cfsetospeed(&tty, speed);

    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~HUPCL;
    tty.c_cc[VMIN] = 1;
    tty.c_cc[VTIME] = 0;
    tcsetattr(fd, TCSANOW, &tty);
    tcflush(fd, TCIOFLUSH);

    std::lock_guard<std::mutex> lk(fd_mu_);
    fd_ = fd;
    return fd;
  }

  void close_port()
  {
    std::lock_guard<std::mutex> lk(fd_mu_);
    if (fd_ >= 0) {
      ::close(fd_);
      fd_ = -1;
    }
  }

  void serial_write(const std::string &data)
  {
    std::lock_guard<std::mutex> lk(fd_mu_);
    if (fd_ < 0) return;
    ::write(fd_, data.c_str(), data.size());
  }

  void on_state(const std_msgs::msg::String::SharedPtr msg)
  {
    std::string key = msg->data;
    std::transform(key.begin(), key.end(), key.begin(), ::tolower);
    key.erase(0, key.find_first_not_of(" \t\r\n"));
    key.erase(key.find_last_not_of(" \t\r\n") + 1);

    char cmd = 0;
    if (key == "stopped") cmd = 'S';
    else if (key == "error") cmd = 'E';
    else if (key == "paused") cmd = 'P';
    else if (key == "running") cmd = 'R';
    else if (key == "off") cmd = 'O';
    else {
      RCLCPP_WARN(get_logger(), "Unknown andon state: '%s'", msg->data.c_str());
      return;
    }
    serial_write(std::string(1, cmd) + "\n");
  }

  void tick()
  {
    std::lock_guard<std::mutex> lk(mu_);
    if (!has_value_) return;
    auto out = std_msgs::msg::Bool();
    out.data = latest_;
    pub_->publish(out);
  }

  static std::string trim(const std::string &s)
  {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    return s.substr(start, s.find_last_not_of(" \t\r\n") - start + 1);
  }

  std::string port_;
  int baud_;
  std::atomic<bool> running_{true};

  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr pub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub_state_;
  rclcpp::TimerBase::SharedPtr timer_;

  std::thread reader_thread_;
  std::mutex mu_;
  bool latest_{false};
  bool has_value_{false};

  std::mutex fd_mu_;
  int fd_{-1};
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<BinPresentNode>());
  rclcpp::shutdown();
  return 0;
}

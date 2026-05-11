#include "serial.h"
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>

SerialMonitor::SerialMonitor(const std::string &port, int baud)
    : port_(port), baud_(baud) {}

SerialMonitor::~SerialMonitor() { stop(); }

bool SerialMonitor::start() {
    running_ = true;
    thread_ = std::thread(&SerialMonitor::read_loop, this);
    return true;
}

void SerialMonitor::stop() {
    running_ = false;
    if (thread_.joinable()) thread_.join();
    if (fd_ >= 0) { close(fd_); fd_ = -1; }
}

bool SerialMonitor::bin_present() const { return present_.load(); }

bool SerialMonitor::rising_edge() {
    return edge_flag_.exchange(false);
}

void SerialMonitor::read_loop() {
    while (running_) {
        fd_ = open(port_.c_str(), O_RDONLY | O_NOCTTY);
        if (fd_ < 0) {
            fprintf(stderr, "Cannot open %s: %s, retrying...\n",
                    port_.c_str(), strerror(errno));
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        struct termios tty{};
        tcgetattr(fd_, &tty);
        cfmakeraw(&tty);
        speed_t sp = (baud_ == 115200) ? B115200 : B9600;
        cfsetispeed(&tty, sp);
        cfsetospeed(&tty, sp);
        tty.c_cflag |= CLOCAL | CREAD;
        tty.c_cflag &= ~HUPCL;
        tcsetattr(fd_, TCSANOW, &tty);

        printf("Serial connected: %s\n", port_.c_str());

        char buf[256];
        std::string line;
        while (running_) {
            ssize_t n = read(fd_, buf, sizeof(buf));
            if (n <= 0) break;
            for (ssize_t i = 0; i < n; ++i) {
                if (buf[i] == '\n' || buf[i] == '\r') {
                    if (line == "1") {
                        bool was = prev_.exchange(true);
                        present_ = true;
                        if (!was) edge_flag_ = true;
                    } else if (line == "0") {
                        prev_ = false;
                        present_ = false;
                    }
                    line.clear();
                } else {
                    line += buf[i];
                }
            }
        }
        close(fd_);
        fd_ = -1;
        if (running_) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }
}

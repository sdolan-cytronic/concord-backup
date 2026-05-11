#pragma once
#include <string>
#include <atomic>
#include <thread>

class SerialMonitor {
public:
    SerialMonitor(const std::string &port, int baud);
    ~SerialMonitor();

    bool start();
    void stop();
    bool bin_present() const;
    bool rising_edge();

private:
    void read_loop();

    std::string port_;
    int baud_;
    int fd_ = -1;
    std::atomic<bool> present_{false};
    std::atomic<bool> prev_{false};
    std::atomic<bool> edge_flag_{false};
    std::atomic<bool> running_{false};
    std::thread thread_;
};

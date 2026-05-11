#pragma once
#include <librealsense2/rs.hpp>
#include <opencv2/core.hpp>
#include <string>

struct Intrinsics {
    int width;
    int height;
    float fx, fy, cx, cy;
};

struct CaptureFrame {
    cv::Mat color;
    cv::Mat depth;
    Intrinsics intrinsics;
    double timestamp;
};

class Camera {
public:
    Camera();
    ~Camera();
    bool start();
    void stop();
    bool capture(CaptureFrame &frame);

private:
    rs2::pipeline pipe_;
    rs2::config cfg_;
    bool running_ = false;
};

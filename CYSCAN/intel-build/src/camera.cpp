#include "camera.h"
#include <opencv2/imgproc.hpp>
#include <chrono>
#include <cstdio>

Camera::Camera() {
    cfg_.enable_stream(RS2_STREAM_COLOR, 640, 480, RS2_FORMAT_BGR8, 30);
    cfg_.enable_stream(RS2_STREAM_DEPTH, 640, 480, RS2_FORMAT_Z16, 30);
}

Camera::~Camera() { stop(); }

bool Camera::start() {
    try {
        rs2::pipeline_profile profile = pipe_.start(cfg_);
        auto color_stream = profile.get_stream(RS2_STREAM_COLOR).as<rs2::video_stream_profile>();
        fprintf(stderr, "Camera: %s %dx%d\n",
                profile.get_device().get_info(RS2_CAMERA_INFO_NAME),
                color_stream.width(), color_stream.height());

        // Warm up: discard the first ~30 frames so auto-exposure / AWB converges
        // before any user-visible capture. Without this, startup frames are dark.
        fprintf(stderr, "Warming up auto-exposure...\n");
        for (int i = 0; i < 30; ++i) {
            try { pipe_.wait_for_frames(2000); }
            catch (const rs2::error &) { break; }
        }
        running_ = true;
        return true;
    } catch (const rs2::error &e) {
        fprintf(stderr, "RealSense start failed: %s\n", e.what());
        return false;
    }
}

void Camera::stop() {
    if (running_) {
        pipe_.stop();
        running_ = false;
    }
}

bool Camera::capture(CaptureFrame &frame) {
    if (!running_) return false;
    try {
        rs2::align align(RS2_STREAM_COLOR);
        rs2::frameset fs = pipe_.wait_for_frames(15000);
        fs = align.process(fs);

        auto color = fs.get_color_frame();
        auto depth = fs.get_depth_frame();
        if (!color || !depth) return false;

        frame.color = cv::Mat(
            cv::Size(color.get_width(), color.get_height()),
            CV_8UC3, (void *)color.get_data()).clone();

        frame.depth = cv::Mat(
            cv::Size(depth.get_width(), depth.get_height()),
            CV_16UC1, (void *)depth.get_data()).clone();

        auto intr = color.get_profile().as<rs2::video_stream_profile>().get_intrinsics();
        frame.intrinsics = {
            intr.width, intr.height,
            intr.fx, intr.fy, intr.ppx, intr.ppy
        };

        auto now = std::chrono::system_clock::now();
        frame.timestamp = std::chrono::duration<double>(
            now.time_since_epoch()).count();

        return true;
    } catch (const rs2::error &e) {
        fprintf(stderr, "Capture error: %s\n", e.what());
        return false;
    }
}

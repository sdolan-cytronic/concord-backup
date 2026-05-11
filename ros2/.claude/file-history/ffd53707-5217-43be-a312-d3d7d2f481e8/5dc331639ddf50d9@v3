#pragma once
#include "camera.h"
#include <string>

class Uploader {
public:
    explicit Uploader(const std::string &url, int timeout_sec = 10);
    bool upload(const CaptureFrame &frame, const std::string &machine_id,
                const std::string &tag = "");

private:
    std::string url_;
    int timeout_sec_;
    static std::string get_local_ip();
    static std::string iso_timestamp(double ts);
};

#include "uploader.h"
#include <opencv2/imgcodecs.hpp>
#include <curl/curl.h>
#include <ctime>
#include <cstdio>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>

Uploader::Uploader(const std::string &url, int timeout_sec)
    : url_(url), timeout_sec_(timeout_sec) {}

std::string Uploader::get_local_ip() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) return "unknown";
    struct sockaddr_in serv{};
    serv.sin_family = AF_INET;
    serv.sin_port = htons(80);
    inet_pton(AF_INET, "8.8.8.8", &serv.sin_addr);
    connect(sock, (struct sockaddr *)&serv, sizeof(serv));
    struct sockaddr_in local{};
    socklen_t len = sizeof(local);
    getsockname(sock, (struct sockaddr *)&local, &len);
    close(sock);
    char buf[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &local.sin_addr, buf, sizeof(buf));
    return buf;
}

std::string Uploader::iso_timestamp(double ts) {
    time_t sec = static_cast<time_t>(ts);
    struct tm tm{};
    gmtime_r(&sec, &tm);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", &tm);
    return buf;
}

bool Uploader::upload(const CaptureFrame &frame, const std::string &machine_id,
                      const std::string &tag) {
    std::vector<uchar> color_png, depth_png;
    cv::imencode(".png", frame.color, color_png);
    cv::imencode(".png", frame.depth, depth_png);

    char metadata[512];
    snprintf(metadata, sizeof(metadata),
        R"({"timestamp":%.3f,"timestamp_iso":"%s","machine_id":"%s","machine_ip":"%s",)"
        R"("intrinsics":{"width":%d,"height":%d,"fx":%.4f,"fy":%.4f,"cx":%.4f,"cy":%.4f},"tag":"%s"})",
        frame.timestamp, iso_timestamp(frame.timestamp).c_str(),
        machine_id.c_str(), get_local_ip().c_str(),
        frame.intrinsics.width, frame.intrinsics.height,
        frame.intrinsics.fx, frame.intrinsics.fy,
        frame.intrinsics.cx, frame.intrinsics.cy,
        tag.c_str());

    CURL *curl = curl_easy_init();
    if (!curl) return false;

    curl_mime *mime = curl_mime_init(curl);

    curl_mimepart *part = curl_mime_addpart(mime);
    curl_mime_name(part, "color");
    curl_mime_data(part, reinterpret_cast<const char *>(color_png.data()), color_png.size());
    std::string color_name = tag.empty() ? "color.png" : tag + "_color.png";
    std::string depth_name = tag.empty() ? "depth.png" : tag + "_depth.png";

    curl_mime_filename(part, color_name.c_str());
    curl_mime_type(part, "image/png");

    part = curl_mime_addpart(mime);
    curl_mime_name(part, "depth");
    curl_mime_data(part, reinterpret_cast<const char *>(depth_png.data()), depth_png.size());
    curl_mime_filename(part, depth_name.c_str());
    curl_mime_type(part, "image/png");

    part = curl_mime_addpart(mime);
    curl_mime_name(part, "metadata");
    curl_mime_data(part, metadata, CURL_ZERO_TERMINATED);

    curl_easy_setopt(curl, CURLOPT_URL, url_.c_str());
    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, static_cast<long>(timeout_sec_));

    CURLcode res = curl_easy_perform(curl);
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

    curl_mime_free(mime);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "Upload failed: %s\n", curl_easy_strerror(res));
        return false;
    }
    if (http_code < 200 || http_code >= 300) {
        fprintf(stderr, "Upload HTTP %ld\n", http_code);
        return false;
    }
    return true;
}

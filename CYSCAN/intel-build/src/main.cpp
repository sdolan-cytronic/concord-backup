#include "camera.h"
#include "serial.h"
#include "uploader.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <csignal>
#include <unistd.h>
#include <atomic>
#include <termios.h>
#include <sys/select.h>
#include <opencv2/imgcodecs.hpp>

static std::atomic<bool> g_running{true};
static void on_signal(int) { g_running = false; }

// Restore terminal on exit (raw mode)
static struct termios g_orig_tty;
static bool g_tty_saved = false;
static void restore_tty() {
    if (g_tty_saved) {
        tcsetattr(STDIN_FILENO, TCSANOW, &g_orig_tty);
        g_tty_saved = false;
    }
}
static void on_signal_tty(int s) { restore_tty(); g_running = false; (void)s; }

static bool set_raw_stdin() {
    if (!isatty(STDIN_FILENO)) {
        fprintf(stderr, "stdin is not a TTY — keypress mode requires an interactive terminal\n");
        return false;
    }
    if (tcgetattr(STDIN_FILENO, &g_orig_tty) != 0) {
        perror("tcgetattr");
        return false;
    }
    g_tty_saved = true;
    atexit(restore_tty);

    struct termios raw = g_orig_tty;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) {
        perror("tcsetattr");
        return false;
    }
    return true;
}

static void usage() {
    fprintf(stderr,
        "Usage: intel [options]\n"
        "  --upload-url URL    Upload server (default: http://localhost:9091/api/upload)\n"
        "  --serial PORT       Opta serial port (default: /dev/arduino_opta)\n"
        "  --baud RATE         Serial baud rate (default: 115200)\n"
        "  --machine-id ID     Machine identifier (default: hostname)\n"
        "  --timeout SEC       Upload timeout (default: 10)\n"
        "  --no-serial         Run without serial (capture on timer)\n"
        "  --interval SEC      Timer interval when --no-serial (default: 5)\n"
        "  --keypress          Capture & upload on every keypress (q to quit)\n"
    );
}

int main(int argc, char **argv) {
    std::string upload_url = "http://localhost:9091/api/upload";
    std::string serial_port = "/dev/arduino_opta";
    int baud = 115200;
    std::string machine_id;
    int timeout = 10;
    bool use_serial = true;
    bool keypress_mode = false;
    int interval = 5;

    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--upload-url") && i + 1 < argc) upload_url = argv[++i];
        else if (!strcmp(argv[i], "--serial") && i + 1 < argc) serial_port = argv[++i];
        else if (!strcmp(argv[i], "--baud") && i + 1 < argc) baud = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--machine-id") && i + 1 < argc) machine_id = argv[++i];
        else if (!strcmp(argv[i], "--timeout") && i + 1 < argc) timeout = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--no-serial")) use_serial = false;
        else if (!strcmp(argv[i], "--interval") && i + 1 < argc) interval = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--keypress")) { keypress_mode = true; use_serial = false; }
        else if (!strcmp(argv[i], "--help")) { usage(); return 0; }
    }

    if (machine_id.empty()) {
        char buf[256];
        gethostname(buf, sizeof(buf));
        machine_id = buf;
    }

    signal(SIGINT, keypress_mode ? on_signal_tty : on_signal);
    signal(SIGTERM, keypress_mode ? on_signal_tty : on_signal);

    setvbuf(stdout, nullptr, _IOLBF, 0);  // line-buffered for live console output

    printf("intel — capture & upload\n");
    printf("  upload:  %s\n", upload_url.c_str());
    printf("  serial:  %s\n", use_serial ? serial_port.c_str() : "(disabled)");
    printf("  machine: %s\n", machine_id.c_str());
    printf("  mode:    %s\n",
           keypress_mode ? "keypress" : (use_serial ? "serial" : "timer"));

    Camera cam;
    if (!cam.start()) {
        fprintf(stderr, "Failed to start camera\n");
        return 1;
    }
    printf("Camera started\n");

    SerialMonitor *serial = nullptr;
    if (use_serial) {
        serial = new SerialMonitor(serial_port, baud);
        serial->start();
    }

    Uploader uploader(upload_url, timeout);
    int captures = 0;
    int failures = 0;

    auto do_capture_upload = [&](const std::string &tag) {
        CaptureFrame frame;
        printf("[%d] Capturing frame...\n", captures + failures + 1);
        fflush(stdout);
        if (!cam.capture(frame)) {
            fprintf(stderr, "  Capture failed\n");
            failures++;
            return;
        }
        printf("  Captured color=%dx%d depth=%dx%d ts=%.3f\n",
               frame.color.cols, frame.color.rows,
               frame.depth.cols, frame.depth.rows,
               frame.timestamp);
        printf("  Uploading to %s ...\n", upload_url.c_str());
        fflush(stdout);
        if (uploader.upload(frame, machine_id, tag)) {
            captures++;
            printf("  OK — %d uploaded, %d failed\n", captures, failures);
        } else {
            failures++;
            printf("  FAILED — %d uploaded, %d failed\n", captures, failures);
        }
        fflush(stdout);
    };

    // Startup capture
    printf("Startup capture...\n");
    do_capture_upload("startup");

    if (keypress_mode) {
        if (!set_raw_stdin()) {
            cam.stop();
            return 1;
        }
        printf("\n=== KEYPRESS MODE ===\n");
        printf("Press any key to capture+upload. Press 'q' or Ctrl-C to quit.\n");
        fflush(stdout);

        while (g_running) {
            fd_set rfds;
            FD_ZERO(&rfds);
            FD_SET(STDIN_FILENO, &rfds);
            struct timeval tv{ 0, 200000 };  // 200ms — lets us notice g_running
            int rv = select(STDIN_FILENO + 1, &rfds, nullptr, nullptr, &tv);
            if (rv < 0) {
                if (errno == EINTR) continue;
                perror("select");
                break;
            }
            if (rv == 0) continue;

            char c;
            ssize_t n = read(STDIN_FILENO, &c, 1);
            if (n <= 0) break;

            if (c == 'q' || c == 'Q' || c == 3 /* Ctrl-C */) {
                printf("\nQuit key received\n");
                break;
            }

            // Render printable keys; show codes for control chars
            if (c >= 32 && c < 127) {
                printf("\nKey '%c' pressed\n", c);
            } else {
                printf("\nKey 0x%02x pressed\n", (unsigned char)c);
            }
            fflush(stdout);

            char tag[32];
            snprintf(tag, sizeof(tag), "key_%c", (c >= 32 && c < 127) ? c : '?');
            do_capture_upload(tag);
        }

        restore_tty();
    } else {
        while (g_running) {
            bool trigger = false;

            if (use_serial) {
                if (serial->rising_edge()) trigger = true;
                else { usleep(50000); continue; }
            } else {
                sleep(interval);
                if (!g_running) break;
                trigger = true;
            }

            if (!trigger) continue;
            do_capture_upload("");
        }
    }

    printf("\nShutting down — %d captures, %d failures\n", captures, failures);
    if (serial) { serial->stop(); delete serial; }
    cam.stop();
    return 0;
}

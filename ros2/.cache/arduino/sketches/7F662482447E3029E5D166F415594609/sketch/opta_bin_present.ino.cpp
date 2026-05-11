#include <Arduino.h>
#line 1 "/tmp/opta_bin_present/opta_bin_present.ino"
// Simple bin-present sensor — plain serial, no micro-ROS
// Reads proximity sensor on A0 and prints "1" (detected) or "0" (not detected)
// over USB serial at 115200 baud every 100ms.

const int PROX_PIN = A0;
const int LED_PIN  = LED_BUILTIN;
const int BIN_LED  = LED_D0;
const int DETECTION_THRESHOLD = 300;

#line 10 "/tmp/opta_bin_present/opta_bin_present.ino"
void setup();
#line 17 "/tmp/opta_bin_present/opta_bin_present.ino"
void loop();
#line 10 "/tmp/opta_bin_present/opta_bin_present.ino"
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BIN_LED, OUTPUT);
  pinMode(PROX_PIN, INPUT);
}

void loop() {
  int value = analogRead(PROX_PIN);
  bool detected = (value > DETECTION_THRESHOLD);

  digitalWrite(BIN_LED, detected ? HIGH : LOW);
  digitalWrite(LED_PIN, detected ? HIGH : LOW);

  Serial.println(detected ? "1" : "0");
  delay(100);
}


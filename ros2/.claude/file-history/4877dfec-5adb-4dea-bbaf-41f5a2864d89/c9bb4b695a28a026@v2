// Bin-present sensor + andon tower — plain serial
// A0: proximity sensor
// D0: red light (top)
// D1: yellow light (middle)
// D2: green light (bottom)
//
// Serial @ 115200:
//   TX: "0" or "1" every 100ms (bin presence)
//   RX: state commands terminated by \n:
//     S  = Stopped  (solid red)
//     E  = Error    (flashing yellow)
//     P  = Paused   (solid yellow)
//     R  = Running  (solid green)
//     O  = Off      (all lights off)

const int PROX_PIN   = A0;
const int LED_PIN    = LED_BUILTIN;
const int RED_PIN    = D0;
const int YELLOW_PIN = D1;
const int GREEN_PIN  = D2;
const int DETECTION_THRESHOLD = 300;
const unsigned long TICK_MS  = 100;
const unsigned long FLASH_MS = 500;

unsigned long lastTick  = 0;
unsigned long lastFlash = 0;
bool flashOn = false;

char state = 'O';
char cmdBuf[16];
uint8_t cmdLen = 0;

void applyState() {
  bool red = false, yellow = false, green = false;
  switch (state) {
    case 'S': red = true; break;
    case 'E': yellow = flashOn; break;
    case 'P': yellow = true; break;
    case 'R': green = true; break;
  }
  digitalWrite(RED_PIN, red ? HIGH : LOW);
  digitalWrite(YELLOW_PIN, yellow ? HIGH : LOW);
  digitalWrite(GREEN_PIN, green ? HIGH : LOW);
}

void handleCmd() {
  if (cmdLen == 1) {
    char c = cmdBuf[0];
    if (c == 'S' || c == 'E' || c == 'P' || c == 'R' || c == 'O') {
      state = c;
      applyState();
    }
  }
}

void handleChar(char c) {
  if (c == '\n' || c == '\r') {
    if (cmdLen > 0) handleCmd();
    cmdLen = 0;
  } else if (cmdLen < sizeof(cmdBuf) - 1) {
    cmdBuf[cmdLen++] = c;
  } else {
    cmdLen = 0;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PROX_PIN, INPUT);
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  digitalWrite(RED_PIN, LOW);
  digitalWrite(YELLOW_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
}

void loop() {
  while (Serial.available()) {
    handleChar((char)Serial.read());
  }

  unsigned long now = millis();

  if (state == 'E' && now - lastFlash >= FLASH_MS) {
    lastFlash = now;
    flashOn = !flashOn;
    applyState();
  }

  if (now - lastTick >= TICK_MS) {
    lastTick = now;
    int value = analogRead(PROX_PIN);
    bool detected = (value > DETECTION_THRESHOLD);
    digitalWrite(LED_PIN, detected ? HIGH : LOW);
    Serial.println(detected ? "1" : "0");
  }
}

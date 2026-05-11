# Arduino Opta — Bin Present + Andon Tower

## IO Pin Map

```
 Arduino Opta
┌────────────────────────────────────────────────────────┐
│                                                        │
│  TOP STRIP — relay outputs (8 pins, 4 relays)          │
│  ─────────────────────────────────────────              │
│   Pin 1 COM ┐                                          │
│   Pin 2 NO  ┘ Relay 1 (code: D0) ──► Red    (top)     │
│   Pin 3 COM ┐                                          │
│   Pin 4 NO  ┘ Relay 2 (code: D1) ──► Yellow (middle)  │
│   Pin 5 COM ┐                                          │
│   Pin 6 NO  ┘ Relay 3 (code: D2) ──► Green  (bottom)  │
│   Pin 7 COM ┐                                          │
│   Pin 8 NO  ┘ Relay 4 (code: D3) ──► Buzzer           │
│                                                        │
│  BOTTOM STRIP — power + inputs (12 pins)               │
│  ───────────────────────────────────────                │
│   Pin 1-2 (+), Pin 3-4 (-) ── 12-24 VDC power         │
│   Pin 5  I1 (code: A0) ◄── Proximity Sensor            │
│   Pin 6  I2 (code: A1)     (threshold: 300)           │
│   Pin 7  I3 (code: A2)                                │
│   Pin 8  I4 (code: A3)                                │
│   Pin 9  I5 (code: A4)                                │
│   Pin 10 I6 (code: A5)                                │
│   Pin 11 I7 (code: A6)                                │
│   Pin 12 I8 (code: A7)                                │
│                                                        │
│  STATUS                                                │
│  ──────                                                │
│   LED_BUILTIN ── Bin Detected                          │
│                                                        │
│  SERIAL (USB-C, 115200 baud)                           │
│  ───────────────────────────                           │
│   TX ──► "0" / "1"  (100ms)                           │
│   RX ◄── S / E / P / R / O                            │
│          Z0 / Z1                                       │
│                                                        │
└────────────────────────────────────────────────────────┘
```

## Andon States

| Command | State   | Lights                          |
|---------|---------|----------------------------------|
| `S`     | Stopped | Solid red (top)                  |
| `E`     | Error   | Flashing yellow (middle, 500ms)  |
| `P`     | Paused  | Solid yellow (middle)            |
| `R`     | Running | Solid green (bottom)             |
| `O`     | Off     | All lights off                   |

Buzzer is independent: `Z1` on, `Z0` off.

## Andon Tower

```
         ┌───────────┐
         │  ● ● ● ●  │   ◄── RED (D0)
         │  ● RED  ●  │       Solid = Stopped
         │  ● ● ● ●  │
         ├───────────┤
         │  ● ● ● ●  │   ◄── YELLOW (D1)
         │  ● YEL  ●  │       Solid = Paused
         │  ● ● ● ●  │       Flash = Error (500ms)
         ├───────────┤
         │  ● ● ● ●  │   ◄── GREEN (D2)
         │  ● GRN  ●  │       Solid = Running
         │  ● ● ● ●  │
         ├───────────┤
         │  ♪ ♪ ♪ ♪  │   ◄── BUZZER (D3)
         │  ♪ BZR  ♪  │       Independent on/off
         │  ♪ ♪ ♪ ♪  │
         ├───────────┤
         │     ||     │
         │     ||     │   ◄── mounting pole
         │     ||     │
         └─────┘└─────┘

  STATE         RED    YELLOW   GREEN   BUZZER
  ─────────     ───    ──────   ─────   ──────
  Stopped (S)    ON     off      off     opt
  Error   (E)   off    FLASH    off     opt
  Paused  (P)   off     ON      off     opt
  Running (R)   off     off      ON     opt
  Off     (O)   off     off      off    opt
```

## ROS 2 Topics

| Topic          | Type              | Direction | Description              |
|----------------|-------------------|-----------|--------------------------|
| `bin_present`  | `std_msgs/Bool`   | Publish   | Proximity sensor state   |
| `andon/state`  | `std_msgs/String` | Subscribe | `stopped` `error` `paused` `running` `off` |
| `andon/buzzer` | `std_msgs/Bool`   | Subscribe | Buzzer on/off            |

## Usage

### Flash firmware

```bash
mkdir -p /tmp/opta_bin_present
cp ~/cypick/opta/opta_bin_present.ino /tmp/opta_bin_present/
arduino-cli compile --fqbn arduino:mbed_opta:opta /tmp/opta_bin_present
arduino-cli upload --fqbn arduino:mbed_opta:opta -p /dev/ttyACM0 /tmp/opta_bin_present
```

### Build and run the ROS node

```bash
colcon build --packages-select opta_bridge
source install/setup.bash
ros2 run opta_bridge bin_present_node --ros-args -p port:=/dev/ttyACM0
```

### Test andon lights

**Note:** YAML treats `off`, `on`, `true`, `false` as booleans — always single-quote the state value.

```bash
ros2 topic pub --once /andon/state std_msgs/String "{data: 'stopped'}"   # solid red
ros2 topic pub --once /andon/state std_msgs/String "{data: 'error'}"     # flashing yellow
ros2 topic pub --once /andon/state std_msgs/String "{data: 'paused'}"    # solid yellow
ros2 topic pub --once /andon/state std_msgs/String "{data: 'running'}"   # solid green
ros2 topic pub --once /andon/state std_msgs/String "{data: 'off'}"       # all off
```

### Test buzzer

```bash
ros2 topic pub --once /andon/buzzer std_msgs/Bool "data: true"           # buzzer on
ros2 topic pub --once /andon/buzzer std_msgs/Bool "data: false"          # buzzer off
```

### Check bin presence

```bash
ros2 topic echo /bin_present
```

## Physical Wiring

```
                              Arduino Opta
    ┌──────────────────────────────────────────────────────────────┐
    │                                                              │
    │  TOP TERMINAL STRIP — 8 pins, relay outputs (SPST dry contact)
    │  Odd pins = COM, Even pins = NO                              │
    │                                                              │
    │  Pin 1 ── Relay 1 COM ─── 24V ◄─── external supply (+)      │
    │  Pin 2 ── Relay 1 NO  ──────────────── Red light (top)       │
    │  Pin 3 ── Relay 2 COM ─── 24V          (code: D0)           │
    │  Pin 4 ── Relay 2 NO  ──────────────── Yellow light (mid)    │
    │  Pin 5 ── Relay 3 COM ─── 24V          (code: D1)           │
    │  Pin 6 ── Relay 3 NO  ──────────────── Green light (bot)     │
    │  Pin 7 ── Relay 4 COM ─── 24V          (code: D2)           │
    │  Pin 8 ── Relay 4 NO  ──────────────── Buzzer                │
    │                             (code: D3)                       │
    │                                                              │
    │  All COM pins (1,3,5,7) jumpered to 24V supply.              │
    │  Each NO pin switches 24V to its load when relay closes.     │
    │  Loads return to 24V GND (not shown).                        │
    │                                                              │
    │  BOTTOM TERMINAL STRIP — 12 pins, power + inputs             │
    │                                                              │
    │  Pin 1 ── +  ┐                                               │
    │  Pin 2 ── +  ┤ 12–24 VDC power supply                       │
    │  Pin 3 ── -  ┤                                               │
    │  Pin 4 ── -  ┘                                               │
    │  Pin 5 ── I1 (code: A0) ────── Proximity sensor signal       │
    │  Pin 6 ── I2 (code: A1)                                      │
    │  Pin 7 ── I3 (code: A2)                                      │
    │  Pin 8 ── I4 (code: A3)                                      │
    │  Pin 9 ── I5 (code: A4)                                      │
    │  Pin 10 ─ I6 (code: A5)                                      │
    │  Pin 11 ─ I7 (code: A6)                                      │
    │  Pin 12 ─ I8 (code: A7)                                      │
    │                                                              │
    │  USB-C ──────┐                                               │
    └──────────────┼───────────────────────────────────────────────┘
                   │
              USB cable
             115200 baud
                   │
            ┌──────┴──────┐
            │  LINUX PC   │
            │ /dev/       │
            │ arduino_opta│
            └─────────────┘

  Wiring summary:
    Top pin 1,3,5,7 (COM) ─── jumper to 24V supply (+)
    Top pin 2 (Relay 1 NO) ── Red light ──── return to 24V GND
    Top pin 4 (Relay 2 NO) ── Yellow light ─ return to 24V GND
    Top pin 6 (Relay 3 NO) ── Green light ── return to 24V GND
    Top pin 8 (Relay 4 NO) ── Buzzer ─────── return to 24V GND
    Bottom pin 5 (I1) ─────── Proximity sensor signal
    Proximity sensor GND ──── Bottom pin 3 or 4 (-)
```

## Data Flow

```
                   ┌──────────┐
                   │  Arduino │
                   │   Opta   │
                   └────┬─────┘
              TX "0"/"1"│▼  ▲ RX "S"/"E"/"P"/"R"/"O"/"Z0"/"Z1"
               (100ms)  │   │
                   ┌────┴───┴────┐
                   │ bin_present │        ROS 2 TOPICS
                   │   _node.py  │     ─────────────────
                   └──┬───┬───┬──┘
                      │   │   │
         ┌────────────┘   │   └────────────┐
         ▼                ▼                ▼
   bin_present      andon/state      andon/buzzer
   (Bool)           (String)         (Bool)
   pub ──►          ◄── sub          ◄── sub
         │                ▲                ▲
         │                │                │
         ▼                │                │
 ┌───────────────┐   ┌────┴────────────────┴──┐
 │  line_item    │   │   other nodes /        │
 │  _server.py   │   │   future autopack      │
 │  (state       │   │   integration          │
 │   machine)    │   └────────────────────────┘
 └───────┬───────┘
         │  /line_item (ROS service)
         │
 ┌───────┴───────┐          ┌─────────────────────┐
 │  api_node.py  │◄── HTTP ─┤   WMS / External    │
 │  Flask :5000  │          │   Systems            │
 ├───────────────┤          └─────────────────────┘
 │               │
 │ GET /operator ├──── serves ────► ┌──────────────────────┐
 │               │                  │  operator.html       │
 │ GET /api/     │◄── polls 1s ────┤  (browser)           │
 │  autopack/    │                  │                      │
 │  status       │                  │  ┌────────────────┐  │
 │               │                  │  │ System Running │  │
 │ POST /api/    │◄── clicks ──────┤  │  (green pulse) │  │
 │  autopack/    │   Abort /       │  └────────────────┘  │
 │  recover      │   Continue      │         or           │
 │               │                  │  ┌────────────────┐  │
 │ POST /api/    │◄── Autopack ──  │  │ ⚠ Pack Error   │  │
 │  autopack/    │   sends error   │  │ Order: ORD-123 │  │
 │  error        │                  │  │ "Carton jam.." │  │
 │               │                  │  │                │  │
 └───────────────┘                  │  │ [Abort][Cont.] │  │
                                    │  └────────────────┘  │
                                    └──────────────────────┘
```

## Operator Recovery Flow

```
  Autopack                 api_node              Operator
  (pack system)            (:5000)               (browser)
       │                      │                      │
       │  POST /api/          │                      │
       │  autopack/error      │                      │
       │  {order_id,message}  │                      │
       │─────────────────────►│                      │
       │                      │  poll /api/          │
       │                      │  autopack/status     │
       │                      │◄─────────────────────│
       │                      │  {has_error: true,   │
       │                      │   order_id, message} │
       │                      │─────────────────────►│
       │                      │                      │
       │                      │      ┌───────────────┤
       │                      │      │ Operator sees │
       │                      │      │ error card,   │
       │                      │      │ inspects pack │
       │                      │      │ station,      │
       │                      │      │ clears jam    │
       │                      │      └───────────────┤
       │                      │                      │
       │                      │  POST /api/          │
       │                      │  autopack/recover    │
       │                      │  {action: "continue"}│
       │                      │◄─────────────────────│
       │                      │                      │
       │                      │  ── resumes ──►      │
       │                      │     picking          │
       │                      │     workflow         │
       │                      │                      │
```

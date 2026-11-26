# Chai-breaker-detector-workshop
# Chai Break Detector

A beginner-friendly computer vision and IoT project. The camera detects a cup, Google Colab sends an MQTT message, and an ESP32 in Wokwi blinks a red LED.

## How it works

1. Colab camera captures an image.
2. YOLO checks whether it sees a cup.
3. Colab sends `chai` when a cup is detected, or `off` when it is not.
4. The ESP32 receives the message through MQTT.
5. The red LED blinks while `chai` mode is active.

## Project files

- `sketch.ino` — ESP32 and MQTT code
- `diagram.json` — Wokwi circuit layout
- `libraries.txt` — Wokwi library list
- `wokwi-project.txt` — Wokwi project information
- `Iot Chai break detector.ipynb` — Google Colab notebook
- `wokwi_setup.png` — Wokwi circuit screenshot

## Wokwi circuit

The ESP32 uses a red LED connected to GPIO 27 through a 220 Ω resistor. Connect the LED's other side to GND.

## ESP32 code

The complete ESP32 code is in [`sketch.ino`](sketch.ino). Its main MQTT behavior is:

```cpp
// Use the same topic in Colab and Wokwi.
const char* BROKER = "test.mosquitto.org";
const int MQTT_PORT = 1883;
const char* TOPIC = "ssse/w4/aasiya07hm25cr010/cmd";

const int RED_LED = 27;

bool chaiMode = false;
bool redState = false;
unsigned long lastBlinkTime = 0;

void handleMessage(String msg) {
  if (msg == "chai") {
    chaiMode = true;
  } else if (msg == "off") {
    chaiMode = false;
    redState = false;
    digitalWrite(RED_LED, LOW);
  }
}

void blinkChaiLED() {
  if (chaiMode && millis() - lastBlinkTime >= 700) {
    lastBlinkTime = millis();
    redState = !redState;
    digitalWrite(RED_LED, redState);
  }
}
The full sketch also contains Wi-Fi setup, MQTT connection, and message subscription code. See [`sketch.ino`](sketch.ino).
Colab code
The full runnable code is in [`Iot Chai break detector.ipynb`](Iot%20Chai%20break%20detector.ipynb). The key settings are:
BROKER = "test.mosquitto.org"
TOPIC = "ssse/w4/aasiya07hm25cr010/cmd"

TARGET = "cup"
ON_MSG = "chai"
OFF_MSG = "off"
The notebook uses YOLO to detect a cup and sends the corresponding MQTT message:
if cup_detected:
    send("chai")
else:
    send("off")
if cup_detected:
    send("chai")
else:
    send("off")

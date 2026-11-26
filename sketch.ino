# include <WiFi.h>
# include <PubSubClient.h>

// =====================================
// WIFI CONFIGURATION
// =====================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// =====================================
// MQTT CONFIGURATION
// =====================================

const char* BROKER = "test.mosquitto.org";
const int MQTT_PORT = 1883;

const char* TOPIC = "ssse/w4/aasiya07hm25cr010/cmd";

// =====================================
// GPIO CONFIGURATION
// =====================================

const int GREEN_LED = 26;
const int RED_LED = 27;
const int BUZZER = 25;

bool chaiMode = false;
bool redState = false;
unsigned long lastBlinkTime = 0;

// =====================================
// NETWORK OBJECTS
// =====================================

WiFiClient espClient;
PubSubClient mqtt(espClient);

// =====================================
// TIMERS
// =====================================

unsigned long lastMqttAttempt = 0;

const unsigned long MQTT_RETRY_INTERVAL = 5000;

// =====================================
// LED CONTROL
// =====================================

void setLEDs(bool green, bool red) {

  digitalWrite(GREEN_LED, green ? HIGH : LOW);
  digitalWrite(RED_LED, red ? HIGH : LOW);

}

// =====================================
// BUZZER
// =====================================

void beep(int duration) {

  unsigned long start = millis();

  while (millis() - start < (unsigned long)duration) {

    digitalWrite(BUZZER, HIGH);
    delayMicroseconds(500);

    digitalWrite(BUZZER, LOW);
    delayMicroseconds(500);

  }

  digitalWrite(BUZZER, LOW);

}

// =====================================
// MQTT MESSAGE CALLBACK
// =====================================

void onMessage(char* topic, byte* payload, unsigned int len) {

  String msg = "";

  for (unsigned int i = 0; i < len; i++) {
    msg += (char)payload[i];
  }

  msg.trim();

  Serial.println("\n======================");
  Serial.print("COMMAND RECEIVED: ");
  Serial.println(msg);

  if (msg == "led") {

    // GREEN ON, RED OFF
    setLEDs(true, false);

    digitalWrite(BUZZER, LOW);

    Serial.println("GREEN LED: ON");
    Serial.println("RED LED: OFF");

  }

  else if (msg == "buzz") {

    // RED ON, GREEN OFF
    setLEDs(false, true);

    Serial.println("RED LED: ON");
    Serial.println("GREEN LED: OFF");
    Serial.println("BUZZER: ON");

    beep(400);

    Serial.println("BUZZER: OFF");
    Serial.println("RED LED REMAINS ON");

  }

else if (msg == "chai") {
  chaiMode = true;
  redState = false;
  lastBlinkTime = millis();
  setLEDs(false, false);
  digitalWrite(BUZZER, LOW);
  Serial.println("CHAI DETECTED: slow red blink");
}

  else if (msg == "off") {
    chaiMode = false;
redState = false;

    // EVERYTHING OFF
    setLEDs(false, false);

    digitalWrite(BUZZER, LOW);

    Serial.println("GREEN LED: OFF");
    Serial.println("RED LED: OFF");
    Serial.println("BUZZER: OFF");

  }

  else {

    Serial.println("UNKNOWN COMMAND");

  }

  Serial.println("======================");

}

// =====================================
// WIFI CONNECTION
// =====================================

void connectWiFi() {

  Serial.println("\nConnecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 50) {

    delay(300);
    Serial.print(".");

    attempts++;

  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  }

  else {

    Serial.println("\nWiFi Connection Failed!");

    Serial.print("Status: ");
    Serial.println(WiFi.status());

  }

}

// =====================================
// MQTT CONNECTION
// =====================================

void connectMqtt() {

  if (mqtt.connected()) return;

  Serial.println("\nConnecting to HiveMQ...");

  // Generate a unique client ID
  String clientID = "ESP32-";
  clientID += String((uint32_t)esp_random(), HEX);

  if (mqtt.connect(clientID.c_str())) {

    Serial.println("MQTT CONNECTED!");

    if (mqtt.subscribe(TOPIC)) {

      Serial.println("SUBSCRIPTION SUCCESSFUL!");

      Serial.print("Topic: ");
      Serial.println(TOPIC);

    }

    else {

      Serial.println("Subscription Failed!");

    }

  }

  else {

    Serial.print("MQTT CONNECTION FAILED!");
    Serial.print(" Error Code: ");
    Serial.println(mqtt.state());

  }

}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  Serial.println("\nESP32 MQTT CONTROL SYSTEM");
  Serial.println("=========================");

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  setLEDs(false, false);
  digitalWrite(BUZZER, LOW);

  // Connect WiFi
  connectWiFi();

  // Configure MQTT
  mqtt.setServer(BROKER, MQTT_PORT);
  mqtt.setCallback(onMessage);

  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(10);

  Serial.println("\nSYSTEM READY!");

}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  // Check WiFi
  if (WiFi.status() != WL_CONNECTED) {

    if (millis() - lastMqttAttempt >= MQTT_RETRY_INTERVAL) {

      lastMqttAttempt = millis();

      Serial.println("WiFi disconnected. Reconnecting...");

      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASS, 6);

    }

    return;

  }

  // Check MQTT
  if (!mqtt.connected()) {

    if (millis() - lastMqttAttempt >= MQTT_RETRY_INTERVAL) {

      lastMqttAttempt = millis();

      connectMqtt();

    }

  }

  else {

    mqtt.loop();

  }
  if (chaiMode && millis() - lastBlinkTime >= 700) {
  lastBlinkTime = millis();
  redState = !redState;
  digitalWrite(RED_LED, redState);
}

}

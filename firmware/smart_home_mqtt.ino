#include <WiFi.h>
#include <PubSubClient.h>

// Replace with your own lab network and MQTT broker settings.
const char* WIFI_SSID = "YOUR_2G_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* MQTT_HOST = "192.168.1.10"; // LAN IP of the Mosquitto/Node-RED computer
const uint16_t MQTT_PORT = 1883;
const char* CLIENT_ID = "esp32-smart-home-lab-01";
const char* COMMAND_TOPIC = "home/lab/light/set";
const char* STATE_TOPIC = "home/lab/light/state";

constexpr uint8_t RELAY_PIN = 26; // Verify for your exact ESP32 board.
constexpr bool RELAY_ACTIVE_LOW = true; // Set false only if module is active-high.

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
bool relayOn = false;
unsigned long lastReconnectAttempt = 0;

void setRelay(bool on) {
  relayOn = on;
  const uint8_t activeLevel = RELAY_ACTIVE_LOW ? LOW : HIGH;
  const uint8_t inactiveLevel = RELAY_ACTIVE_LOW ? HIGH : LOW;
  digitalWrite(RELAY_PIN, on ? activeLevel : inactiveLevel);
}

void publishState() {
  mqtt.publish(STATE_TOPIC, relayOn ? "ON" : "OFF", true);
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) message += (char)payload[i];
  message.trim();
  Serial.printf("Command on %s: %s\n", topic, message.c_str());

  if (String(topic) != COMMAND_TOPIC) return;
  if (message.equalsIgnoreCase("ON")) setRelay(true);
  else if (message.equalsIgnoreCase("OFF")) setRelay(false);
  else {
    Serial.println("Ignored command: send ON or OFF");
    return;
  }
  publishState();
}

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.printf("Connecting to Wi-Fi: %s\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  const unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) delay(250);
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Wi-Fi connected; IP="); Serial.println(WiFi.localIP());
  } else Serial.println("Wi-Fi connection timed out; will retry");
}

bool connectMqtt() {
  if (mqtt.connected()) return true;
  String clientId = String(CLIENT_ID) + "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  if (mqtt.connect(clientId.c_str())) {
    Serial.println("MQTT connected");
    mqtt.subscribe(COMMAND_TOPIC);
    publishState();
    return true;
  }
  Serial.printf("MQTT connect failed, state=%d\n", mqtt.state());
  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false); // Safe default: relay off at boot.
  Serial.println("Booting Smart Home MQTT demo");
  connectWiFi();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setBufferSize(256);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected() && millis() - lastReconnectAttempt > 3000) {
    lastReconnectAttempt = millis();
    connectMqtt();
  }
  mqtt.loop();
  delay(5);
}

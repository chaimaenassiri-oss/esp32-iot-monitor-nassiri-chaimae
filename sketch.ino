#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHT_PIN     4
#define DHT_TYPE    DHT22
#define LED_GREEN   2
#define LED_RED     5
#define BUTTON_PIN  15

const char* WIFI_SSID     = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";
const char* MQTT_BROKER   = "broker.hivemq.com";
const int   MQTT_PORT     = 1883;
const char* MQTT_TOPIC    = "iotmonitor/chaimae-nassiri/temperature"; 
const char* DEVICE_ID     = "esp32-labo-01";

const float TEMP_MIN_OK = 20.0;
const float TEMP_MAX_OK = 30.0;
const float TEST_TEMP   = 35.0;   

WiFiClient espClient;
PubSubClient mqtt(espClient);
DHT dht(DHT_PIN, DHT_TYPE);

bool testMode = false;
bool lastButtonState = HIGH;
unsigned long lastDebounce = 0;
unsigned long lastMeasure = 0;

void connecterWiFi() {
  Serial.print("Connexion Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Wi-Fi connecté");
}

void connecterMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connexion MQTT");
    String clientId = "esp32-" + String(random(0, 9999));
    if (mqtt.connect(clientId.c_str())) {
      Serial.println();
      Serial.println("MQTT connecté");
    } else {
      Serial.print(" échec, code : ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void gererBouton() {
  bool state = digitalRead(BUTTON_PIN);
  if (state != lastButtonState && millis() - lastDebounce > 50) {
    lastDebounce = millis();
    lastButtonState = state;
    if (state == LOW) {               
      testMode = !testMode;
      Serial.println(testMode ? ">>> MODE TEST ALERTE" : ">>> MODE NORMAL");
    }
  }
}

void mesurer() {
  float temperature = dht.readTemperature();
  float humidite    = dht.readHumidity();

  if (isnan(temperature) || isnan(humidite)) {
    Serial.println("Erreur de lecture du capteur DHT22");
    return;
  }
  if (testMode) temperature = TEST_TEMP;   

  bool alert = temperature > TEMP_MAX_OK;
  bool ok    = temperature >= TEMP_MIN_OK && temperature <= TEMP_MAX_OK;

  digitalWrite(LED_GREEN, ok ? HIGH : LOW);
  digitalWrite(LED_RED, alert ? HIGH : LOW);

  Serial.print("Température : "); Serial.print(temperature); Serial.print(" °C | ");
  Serial.print("Humidité : ");    Serial.print(humidite);    Serial.println(" %");
  if (alert) Serial.println("!!! ALERTE : température > 30 °C !!!");

  String message = "{\"deviceId\":\"" + String(DEVICE_ID) + "\"," +
                   "\"temperature\":" + String(temperature, 1) + "," +
                   "\"unit\":\"C\"," +
                   "\"alert\":" + (alert ? "true" : "false") + "}";

  mqtt.publish(MQTT_TOPIC, message.c_str());
  Serial.print("Publié : ");
  Serial.println(message);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  dht.begin();
  connecterWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!mqtt.connected()) connecterMQTT();
  mqtt.loop();
  gererBouton();

  if (millis() - lastMeasure >= 2000) {
    lastMeasure = millis();
    mesurer();
  }
}


#include <ESP8266WiFi.h>
#include <DHT.h>
#include <KiwisIoT.h>

// -------- WiFi Details --------
const char* ssid = "wifiname";
const char* password = "wifipassword";

// Replace with your KiwisIoT device/topic ID
const char* topic = "dash_ID";

// -------- KiwisIoT --------
KiwisIoT kiwisiot(ssid, password, topic);

// -------- Sensor Pins --------
#define DHTPIN D4
#define DHTTYPE DHT11

#define TRIG_PIN D5
#define ECHO_PIN D6

#define LDR_PIN D0
#define BUZZER_PIN D7

DHT dht(DHTPIN, DHTTYPE);

// -------- Settings --------
const float TANK_DEPTH_CM = 30.0;
const float TEMP_LIMIT = 35.0;
const float HUMIDITY_LIMIT = 80.0;
const float LOW_WATER_LIMIT = 20.0;

// Change to HIGH if your LDR module gives HIGH in darkness.
const int DARK_STATE = LOW;

float temperature = 0;
float humidity = 0;
float distanceCm = -1;
float waterLevel = -1;

int lightStatus = 0;
int alarmStatus = 0;

unsigned long previousSendTime = 0;
const unsigned long SEND_INTERVAL = 5000;

// -------- Ultrasonic Reading --------
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// -------- Water Level --------
float calculateWaterLevel(float distance) {
  if (distance < 0 || distance > TANK_DEPTH_CM) {
    return -1;
  }

  float level =
    ((TANK_DEPTH_CM - distance) / TANK_DEPTH_CM) * 100.0;

  return constrain(level, 0, 100);
}

// -------- Read Sensors --------
void readSensors() {

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  distanceCm = readDistance();
  waterLevel = calculateWaterLevel(distanceCm);

  int ldrValue = digitalRead(LDR_PIN);

  lightStatus = (ldrValue == DARK_STATE) ? 0 : 1;

  alarmStatus = 0;

  if (!isnan(temperature) && temperature > TEMP_LIMIT) {
    alarmStatus = 1;
  }

  if (!isnan(humidity) && humidity > HUMIDITY_LIMIT) {
    alarmStatus = 1;
  }

  if (waterLevel >= 0 && waterLevel < LOW_WATER_LIMIT) {
    alarmStatus = 1;
  }

  digitalWrite(BUZZER_PIN,
               alarmStatus == 1 ? HIGH : LOW);
}

// -------- Send to KiwisIoT --------
void sendToKiwisIoT() {

  if (!isnan(temperature)) {
    kiwisiot.send("0", temperature);
  }

  if (!isnan(humidity)) {
    kiwisiot.send("1", humidity);
  }

  if (waterLevel >= 0) {
    kiwisiot.send("2", waterLevel);
  }

  kiwisiot.send("3", lightStatus);
  kiwisiot.send("4", alarmStatus);

  Serial.println("[TX] Data sent to KiwisIoT");
}

// -------- Serial Monitor --------
void displayData() {

  Serial.println();
  Serial.println("===== POULTRY FARM MONITORING =====");

  if (isnan(temperature)) {
    Serial.println("Temperature: DHT ERROR");
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");
  }

  if (isnan(humidity)) {
    Serial.println("Humidity: DHT ERROR");
  } else {
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  if (distanceCm < 0) {
    Serial.println("Water Distance: Sensor Error");
    Serial.println("Water Level: Unknown");
  } else {
    Serial.print("Water Distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm");

    Serial.print("Water Level: ");
    if (waterLevel >= 0) {
      Serial.print(waterLevel);
      Serial.println(" %");
    } else {
      Serial.println("Below measurement range");
    }
  }

  Serial.print("Light: ");
  Serial.println(lightStatus == 1 ? "BRIGHT" : "DARK");

  Serial.print("Alarm: ");
  Serial.println(alarmStatus == 1 ? "WARNING" : "NORMAL");

  Serial.println("==================================");
}

// -------- Setup --------
void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LDR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  Serial.println();
  Serial.println("Poultry Farm Monitoring Starting...");

  kiwisiot.begin();

  Serial.println("KiwisIoT initialized");
}

// -------- Main Loop --------
void loop() {

  kiwisiot.run();

  readSensors();
  displayData();

  if (millis() - previousSendTime >= SEND_INTERVAL) {

    previousSendTime = millis();

    sendToKiwisIoT();
  }

  delay(1000);
}

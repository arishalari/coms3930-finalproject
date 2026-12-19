#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>

const int SERVO_PIN = 27;

const int HIDDEN_ANGLE = 30;
const int LANDED_ANGLE = 120;

Servo servo;

int zone = 0;
int angle = HIDDEN_ANGLE;

void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  memcpy(&zone, data, sizeof(zone));
}

void setup() {
  Serial.begin(115200);                                  // added

  servo.attach(SERVO_PIN);
  servo.write(angle);

  WiFi.mode(WIFI_STA);
  Serial.println(esp_now_init() == ESP_OK ? "ESP-NOW ok" : "ESP-NOW failed");  // added
  esp_now_register_recv_cb(onReceive);
}

void loop() {
  Serial.println(zone);                                  // added

  int target = (zone == 0) ? HIDDEN_ANGLE : LANDED_ANGLE;
  if (angle < target) angle++;
  if (angle > target) angle--;
  servo.write(angle);

  delay(20);
}
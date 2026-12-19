#include <WiFi.h>
#include <esp_now.h>

const int TRIG_PIN = 26;
const int ECHO_PIN = 27;

uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

int zone = 0;

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  delay(30);

  if (duration == 0) return 300;
  return duration / 58.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  //esp-now setup 
  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, broadcastAddress, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  float distance = (readDistance() + readDistance() + readDistance()) / 3;

  if (distance < 30) {
    zone = 2;
  } else if (distance < 150) {
    zone = 1;
  } else {
    zone = 0;
  }

  esp_now_send(broadcastAddress, (uint8_t *)&zone, sizeof(zone));

  Serial.print(distance);
  Serial.print(" cm   zone ");
  Serial.println(zone);

  delay(200);
}

#include <WiFi.h>
#include <esp_now.h>

const int TRIG_PIN = 26;
const int ECHO_PIN = 27;

// sends to the other boards
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// zone - 0 = nobody near, 1 = getting up, 2 = hand close
int zone = 0;

// sends a sound pulse and returns the distance
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  delay(30);

 // no echo means nothing is close
  if (duration == 0) return 300;
  return duration / 58.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  //esp-now set up 
  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, broadcastAddress, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  // average 3 readings to smooth out jumpy values
  float distance = (readDistance() + readDistance() + readDistance()) / 3;

  if (distance < 30) {
    zone = 2;
  } else if (distance < 150) {
    zone = 1;
  } else {
    zone = 0;
  }

  esp_now_send(broadcastAddress, (uint8_t *)&zone, sizeof(zone));

  // print to serial monitor for testing
  Serial.print(distance);
  Serial.print(" cm   zone ");
  Serial.println(zone);

  delay(200);
}

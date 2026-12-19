#include <WiFi.h>
#include <esp_now.h>
#include <Adafruit_NeoPixel.h>

const int LED_PIN = 25;
const int NUM_LEDS = 16;

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

int zone = 0;

unsigned long brightestStart = 0;
bool wasClose = false;

const unsigned long HOLD_TIME = 10000;
const unsigned long DIM_TIME = 2000;

void onReceive(const uint8_t *mac, const uint8_t *data, int len) {
  if (len == sizeof(int)) {
    memcpy(&zone, data, sizeof(zone));
  }
}

void setup() {
  strip.begin();
  strip.setBrightness(60);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
}

void loop() {

  if (zone == 2 && !wasClose) {
    brightestStart = millis();
    wasClose = true;
  }

  int normalBrightness;
  int brightness;

  if (zone == 0) {
    normalBrightness = 10;
  } else {
    normalBrightness = 35;
  }

  if (wasClose && millis() - brightestStart < HOLD_TIME) {
    brightness = 100;
  }

  else if (wasClose && millis() - brightestStart < HOLD_TIME + DIM_TIME) {
    unsigned long fadeTime = millis() - brightestStart - HOLD_TIME;

    brightness = map(fadeTime, 0, DIM_TIME, 100, normalBrightness);
  }

  else {
    brightness = normalBrightness;
    wasClose = false;
  }

  strip.setBrightness(brightness);

  strip.fill(strip.Color(255, 120, 25));
  strip.show();

  delay(20);
}

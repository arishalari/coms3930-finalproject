
#include <WiFi.h>
#include <esp_now.h>
#include <Adafruit_NeoPixel.h>

const int LED_PIN = 25;
const int NUM_LEDS = 16;

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// 0 = nobody near, 1 = getting up, 2 = hand close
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

  // Start timer when Zone 2 is first detected
  if (zone == 2 && !wasClose) {
    brightestStart = millis();
    wasClose = true;
  }

  int normalBrightness = (zone == 0) ? 10 : 35;
  int brightness;

  // Stay brightest for 10 seconds
  if (wasClose && millis() - brightestStart < HOLD_TIME) {
    brightness = 100;
  }

  // Gradually dim after 10 seconds
  else if (wasClose && millis() - brightestStart < HOLD_TIME + DIM_TIME) {
    unsigned long fadeTime = millis() - brightestStart - HOLD_TIME;

    brightness = map(fadeTime, 0, DIM_TIME, 100, normalBrightness);
  }

  // Return to normal brightness
  else {
    brightness = normalBrightness;
    wasClose = false;
  }

  strip.setBrightness(brightness);

  // Same warm amber color at every brightness
  strip.fill(strip.Color(255, 120, 25));
  strip.show();

  delay(20);
}

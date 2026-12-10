/*
  Board: ESP32 (time from Wi-Fi/NTP).  Libraries: Adafruit SSD1306, Adafruit GFX
  Wiring: SDA - GPIO21, SCL - GPIO22, VCC - 3.3V, GND - GND
  Put frames.h in the same folder as this file.
*/
#include <Wire.h>
#include <WiFi.h>
#include <time.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "frames.h"

// -----------------------------------------
const char* WIFI_SSID = "H155-381_A778";
const char* WIFI_PASS = "Bq7qL6eYAqN";
const char* TIME_ZONE = "Europe/Landon";  //change according to your own timezone see from the readme description
const uint8_t OLED_ADDR = 0x3C;          // try 0x3D if the screen stays blank
const uint16_t FRAME_MS = 40;           
// -----------------------------------------

Adafruit_SSD1306 display(128, 64, &Wire, -1);

uint8_t  frameIdx = 0;
uint32_t lastFrame = 0;

void drawClock() {
  struct tm t;
  bool ok = getLocalTime(&t, 0);
  const int x0 = 66;                      

  if (!ok) {                              // notconnected to the internet yet yet
    display.setTextSize(1);
    display.setCursor(x0, 28);
    display.print("Syncing...");
    return;
  }

  // HH:MM (colon blinks every second)
  char hm[3], mm[3];
  snprintf(hm, sizeof(hm), "%02d", t.tm_hour);
  snprintf(mm, sizeof(mm), "%02d", t.tm_min);
  display.setTextSize(2);
  display.setCursor(x0, 14);
  display.print(hm);
  display.print((t.tm_sec % 2 == 0) ? ":" : " ");
  display.print(mm);

  // seconds
  char ss[8];
  snprintf(ss, sizeof(ss), ":%02d", t.tm_sec);
  display.setTextSize(1);
  display.setCursor(x0 + 42, 34);
  display.print(ss);

  // weekday + date
  char d[16];
  strftime(d, sizeof(d), "%a %d %b", &t);
  display.setCursor(x0 - 1, 50);
  display.print(d);
}

void setup() {
  Wire.begin();                           // SDA 21, SCL 22 on ESP32 dev module
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;) delay(1000);                 // OLED not found
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Connecting to WiFi...");
  display.display();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) delay(250);
  configTzTime(TIME_ZONE, "pool.ntp.org", "time.google.com");
}

void loop() {
  if (millis() - lastFrame < FRAME_MS) return;
  lastFrame = millis();

  display.clearDisplay();

  display.drawBitmap(0, 0, catFrames[frameIdx], CAT_W, CAT_H, SSD1306_WHITE);
  frameIdx = (frameIdx + 1) % CAT_FRAMES;

  drawClock();
  display.display();
}

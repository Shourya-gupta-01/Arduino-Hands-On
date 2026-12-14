#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// --- Wi-Fi Credentials ---
const char* ssid     = "";
const char* password = "";

// --- NTP & Timezone Settings (Default: IST = UTC +5:30) ---
const char* ntpServer       = "pool.ntp.org";
const long  gmtOffset_sec   = 19800;  // 5.5 hours * 3600 seconds (change for other zones)
const int   daylightOffset  = 0;      // Daylight saving offset in seconds

// --- OLED Display Object (128x64 SH1106 I2C) ---
Adafruit_SH1106G display(128, 64, &Wire, -1);

int lastSecond = -1;

void setup() {
  Serial.begin(115200);
  delay(250);

  // Initialize OLED
  display.begin(0x3C, true);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(10, 28);
  display.println(F("Connecting WiFi..."));
  display.display();

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");

  // Sync ESP32 internal RTC with NTP server
  configTime(gmtOffset_sec, daylightOffset, ntpServer);

  struct tm timeinfo;
  display.clearDisplay();
  display.setCursor(16, 28);
  display.println(F("Syncing time..."));
  display.display();

  while (!getLocalTime(&timeinfo)) {
    delay(500);
  }
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return;
  }

  // Only redraw the screen when the second changes
  if (timeinfo.tm_sec != lastSecond) {
    lastSecond = timeinfo.tm_sec;

    char timeStr[10];  // "HH:MM:SS"
    char dateStr[20];  // "Mon, 14 Dec 2026"
    strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);
    strftime(dateStr, sizeof(dateStr), "%a, %d %b %Y", &timeinfo);

    display.clearDisplay();

    // Header label
    display.setTextSize(1);
    display.setCursor(34, 5);
    display.println(F("DIGITAL RTC"));

    // Large centered time (HH:MM:SS)
    display.setTextSize(2);
    display.setCursor(16, 24);
    display.println(timeStr);

    // Centered date below
    display.setTextSize(1);
    display.setCursor(16, 48);
    display.println(dateStr);

    display.display();
  }
}

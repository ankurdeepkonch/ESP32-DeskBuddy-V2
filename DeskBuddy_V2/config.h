#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <Adafruit_SH110X.h>

// Wi-Fi & API Settings
const char* WIFI_SSID    = "YOUR_WIFI_SSID";
const char* WIFI_PASS    = "YOUR_WIFI_PASSWORD";
const char* CITY         = "Bengaluru";
const char* COUNTRY_CODE = "IN";
const char* API_KEY      = "YOUR_OPENWEATHERMAP_API_KEY";
const char* NTP_SERVER   = "pool.ntp.org";
const char* TZ_STRING    = "IST-5:30";

// === [ADDED: Bot Nickname for Boot Greeting] ===
// Change "Kibo" to whatever nickname you choose for DeskBuddy!
#define BOT_NAME "Mimo"
// === [END: Bot Nickname for Boot Greeting] ===

// Hardware Pins
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define SDA_PIN       8
#define SCL_PIN       9
#define TOUCH_PIN     7

// Touch & Timing Constants
const unsigned long TOUCH_CONFIRM_MS    = 60;
const unsigned long HOLD_TO_SWITCH_MS   = 450;    // Original 0.45s hold bar -> next screen
const unsigned long RELEASE_DEBOUNCE    = 60;
const unsigned long SCREEN_TIMEOUT_MS   = 60000;  // 60s sleep
const unsigned long WEATHER_INTERVAL_MS = 600000; // 10 min
// === [UPDATED: Auto-Change Emotion Every 10 Seconds When Untouched] ===
const unsigned long MOOD_CYCLE_MS       = 10000;  // 10 sec
// === [END: Auto-Change Emotion Every 10 Seconds When Untouched] ===
const unsigned long WIFI_RETRY_MS       = 15000;  // 15 sec

// Pages
enum Page {
  PAGE_EYES = 0,
  PAGE_CLOCK,
  PAGE_WEATHER,
  PAGE_WORLD_CLOCK,
  PAGE_FORECAST,
  PAGE_POMODORO,
  PAGE_MESSAGE,
  TOTAL_PAGES
};

// Moods
#define MOOD_NORMAL     0
#define MOOD_HAPPY      1
#define MOOD_SURPRISED  2
#define MOOD_SLEEPY     3
#define MOOD_ANGRY      4
#define MOOD_SAD        5
#define MOOD_EXCITED    6
#define MOOD_LOVE       7
#define MOOD_SUSPICIOUS 8

// Shared Global State
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int currentPage = PAGE_EYES;
int currentMood = MOOD_NORMAL;
bool moodAutoCycle = true;
unsigned long lastMoodChange = 0;

bool screenAsleep = false;
unsigned long lastActivityMs = 0;
float holdProgress = 0.0;

// === [ADDED: Boot QR Screen State & Shared Wake Helper] ===
bool showingBootQR = false;

inline void wakeScreenNow() {
  lastActivityMs = millis();
  if (screenAsleep) {
    screenAsleep = false;
    display.oled_command(SH110X_DISPLAYON);
  }
}
// === [END: Boot QR Screen State & Shared Wake Helper] ===

// Custom Remote Message
String customMessage = "";

// Weather & Network State
bool timeSynced = false;
bool weatherFetched = false;
unsigned long lastWeatherMs = 0;
unsigned long lastWifiTryMs = 0;

float temperature = 0.0;
float feelsLike   = 0.0;
int humidity      = 0;
String weatherMain = "Clouds";
String weatherDesc = "Waiting for WiFi";

struct ForecastDay {
  String dayName;
  int temp;
  String iconType;
};
ForecastDay fcast[3] = {
  {"Wait", 0, "Clouds"},
  {"Wait", 0, "Clouds"},
  {"Wait", 0, "Clouds"}
};

#endif
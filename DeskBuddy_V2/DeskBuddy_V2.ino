#include <Wire.h>
#include "config.h"
#include "bitmaps.h"
#include "eyes.h"
#include "pomodoro.h"
#include "wifi_weather.h"
#include "pages.h"
#include "web_ui.h"

bool touchHolding       = false;
bool switchedThisHold   = false;
unsigned long touchDownAt = 0;
unsigned long touchUpAt   = 0;

void updateTouch() {
  bool isPressed = (digitalRead(TOUCH_PIN) == HIGH);
  unsigned long now = millis();

  if (isPressed) {
    touchUpAt = 0;
    if (!touchHolding) {
      touchHolding = true;
      switchedThisHold = false;
      touchDownAt = now;
    }

    unsigned long heldMs = now - touchDownAt;
    if (heldMs < TOUCH_CONFIRM_MS) { holdProgress = 0.0; return; }

    lastActivityMs = now;
    if (screenAsleep) {
      screenAsleep = false;
      display.oled_command(SH110X_DISPLAYON);
      switchedThisHold = true;
      holdProgress = 0.0;
      return;
    }

    // === [ADDED: Touch on Boot QR Screen Jumps Straight to Eyes] ===
    if (showingBootQR) {
      if (!switchedThisHold) {
        showingBootQR    = false;
        currentPage      = PAGE_EYES;
        moodAutoCycle    = true;
        lastMoodChange   = now;
        lastSaccade      = 0;
        switchedThisHold = true;
      }
      holdProgress = 0.0;
      return;
    }
    // === [END: Touch on Boot QR Screen Jumps Straight to Eyes] ===

    // === [UPDATED: Forward-Only Navigation Using Original 450ms Progress Bar] ===
    if (!switchedThisHold) {
      holdProgress = min(1.0f, (float)(heldMs - TOUCH_CONFIRM_MS) / (float)(HOLD_TO_SWITCH_MS - TOUCH_CONFIRM_MS));
      if (heldMs >= HOLD_TO_SWITCH_MS) {
        if (pomoAlertState == ALERT_BREAK_DONE) dismissBreakDoneAlert();
        currentPage = (currentPage + 1) % TOTAL_PAGES;
        switchedThisHold = true;
        holdProgress = 0.0;
        lastSaccade = 0;
        if (currentPage == PAGE_EYES) {
          moodAutoCycle  = true; // Ensures untouched Eyes screen auto-cycles every 10s
          lastMoodChange = now;
        }
      }
    } else {
      holdProgress = 0.0;
    }
    // === [END: Forward-Only Navigation Using Original 450ms Progress Bar] ===
  } else {
    holdProgress = 0.0;
    if (touchHolding) {
      if (touchUpAt == 0) {
        touchUpAt = now;
      } else if (now - touchUpAt >= RELEASE_DEBOUNCE) {
        // === [UPDATED: Quick Tap Only Dismisses "BREAK DONE!"; Pomodoro Controlled via Web UI] ===
        unsigned long heldMs = touchUpAt - touchDownAt;
        if (!switchedThisHold && heldMs >= TOUCH_CONFIRM_MS && pomoAlertState == ALERT_BREAK_DONE) {
          dismissBreakDoneAlert();
          currentPage = (currentPage + 1) % TOTAL_PAGES;
          lastSaccade = 0;
          if (currentPage == PAGE_EYES) {
            moodAutoCycle  = true;
            lastMoodChange = now;
          }
        }
        // === [END: Quick Tap Only Dismisses "BREAK DONE!"; Pomodoro Controlled via Web UI] ===
        touchHolding = false;
        switchedThisHold = false;
        touchUpAt = 0;
      }
    }
  }

  // Keep screen awake during the brief "FOCUS DONE!" flash banner
  if (!screenAsleep && pomoAlertState != ALERT_FOCUS_DONE && (now - lastActivityMs >= SCREEN_TIMEOUT_MS)) {
    if (pomoAlertState == ALERT_BREAK_DONE) dismissBreakDoneAlert();
    screenAsleep = true;
    display.clearDisplay();
    display.display();
    display.oled_command(SH110X_DISPLAYOFF);
  }
}

void drawTouchProgressBar() {
  if (holdProgress > 0.02f) {
    int barWidth = (int)(holdProgress * SCREEN_WIDTH);
    int barHeight = 1; // 1px razor-thin bar
    display.fillRect(0, SCREEN_HEIGHT - barHeight, barWidth, barHeight, SH110X_WHITE);
  }
}

void setup() {
  Serial.begin(115200);
  randomSeed(micros());

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);
  pinMode(TOUCH_PIN, INPUT_PULLDOWN);

  display.begin(0x3C, true);
  display.setTextColor(SH110X_WHITE);

  leftEye.init(18, 14, 36, 36);
  rightEye.init(74, 14, 36, 36);
  initPomodoro();

  playBootAnimation();

  display.clearDisplay();
  display.setFont(NULL);
  display.setCursor(26, 26);
  display.print("Connecting...");
  display.display();

  startWiFiConnection();
  unsigned long startWait = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startWait < 10000)) {
    delay(200);
  }

  if (WiFi.status() == WL_CONNECTED) {
    syncTimeWithNTP();
    fetchWeatherAndForecast();
    initWebServer();
    // === [ADDED: Show Scannable QR Screen Immediately After Wi-Fi Connects] ===
    showingBootQR = true;
    // === [END: Show Scannable QR Screen Immediately After Wi-Fi Connects] ===
    Serial.print("Web UI ready at: http://deskbuddy.local or http://");
    Serial.println(WiFi.localIP());
  }

  lastMoodChange = millis();
  lastActivityMs = millis();
}

void loop() {
  updateTouch();
  updatePomodoro();
  maintainNetwork();
  if (WiFi.status() == WL_CONNECTED) server.handleClient();

  if (screenAsleep) {
    delay(50);
    return;
  }

  display.clearDisplay();
  // === [ADDED: Render Boot QR Screen When Active] ===
  if (showingBootQR) {
    drawBootQRPage();
  } else {
    switch (currentPage) {
      case PAGE_EYES:        drawEyesPage();       break;
      case PAGE_CLOCK:       drawClockPage();      break;
      case PAGE_WEATHER:     drawWeatherPage();    break;
      case PAGE_WORLD_CLOCK: drawWorldClockPage(); break;
      case PAGE_FORECAST:    drawForecastPage();   break;
      case PAGE_POMODORO:    drawPomodoroPage();   break;
      case PAGE_MESSAGE:     drawMessagePage();    break;
    }
  }
  // === [END: Render Boot QR Screen When Active] ===

  drawTouchProgressBar();
  display.display();
  delay(20);
}
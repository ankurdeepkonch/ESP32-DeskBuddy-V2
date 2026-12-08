#ifndef POMODORO_H
#define POMODORO_H

#include <Preferences.h>
#include <Fonts/FreeSansBold18pt7b.h>
// === [ADDED: Font for Visual Alert Banners] ===
#include <Fonts/FreeSansBold9pt7b.h>
// === [END: Font for Visual Alert Banners] ===
#include "config.h"

Preferences prefs;

// === [ADDED: Custom Focus/Break Durations & Visual Alert States] ===
int focusDurationSec = 25 * 60;
int breakDurationSec = 5 * 60;

enum PomoAlertState {
  ALERT_NONE = 0,
  ALERT_FOCUS_DONE,
  ALERT_BREAK_DONE
};

PomoAlertState pomoAlertState = ALERT_NONE;
unsigned long pomoAlertStartMs = 0;
const unsigned long POMO_FLASH_DURATION_MS = 1600; // 4 full invert flashes (8 x 200ms)
const unsigned long FOCUS_DONE_BANNER_MS   = 3200; // Show "FOCUS DONE!" for 3.2s then auto-start Break
// === [END: Custom Focus/Break Durations & Visual Alert States] ===

bool pomoRunning   = false;
bool pomoIsBreak   = false;
int pomoRemaining  = 25 * 60;
int pomoCompleted  = 0;
unsigned long lastPomoTick = 0;

void initPomodoro() {
  prefs.begin("deskbuddy", false);
  pomoCompleted = prefs.getInt("pomoCount", 0);

  // === [ADDED: Load Saved Custom Focus/Break Minutes from NVS] ===
  int savedFocus = constrain(prefs.getInt("focusMin", 25), 1, 180);
  int savedBreak = constrain(prefs.getInt("breakMin", 5), 1, 60);
  focusDurationSec = savedFocus * 60;
  breakDurationSec = savedBreak * 60;
  pomoRemaining    = focusDurationSec;
  // === [END: Load Saved Custom Focus/Break Minutes from NVS] ===
}

// === [ADDED: Update & Persist Custom Focus/Break Durations] ===
void setPomodoroDurations(int focusMin, int breakMin) {
  focusMin = constrain(focusMin, 1, 180);
  breakMin = constrain(breakMin, 1, 60);

  prefs.putInt("focusMin", focusMin);
  prefs.putInt("breakMin", breakMin);

  focusDurationSec = focusMin * 60;
  breakDurationSec = breakMin * 60;

  pomoAlertState = ALERT_NONE;
  pomoRunning    = false;
  pomoIsBreak    = false;
  pomoRemaining  = focusDurationSec;
}

void dismissBreakDoneAlert() {
  pomoAlertState = ALERT_NONE;
  pomoIsBreak    = false;
  pomoRunning    = false;
  pomoRemaining  = focusDurationSec;
}
// === [END: Update & Persist Custom Focus/Break Durations] ===

void togglePomodoro() {
  // === [ADDED: Clear Any Active Alert on Toggle] ===
  if (pomoAlertState != ALERT_NONE) {
    dismissBreakDoneAlert();
  }
  // === [END: Clear Any Active Alert on Toggle] ===
  pomoRunning = !pomoRunning;
  lastPomoTick = millis();
}

void resetPomodoro() {
  // === [ADDED: Clear Alert & Reset to Custom Focus Duration] ===
  pomoAlertState = ALERT_NONE;
  pomoRunning    = false;
  pomoIsBreak    = false;
  pomoRemaining  = focusDurationSec;
  // === [END: Clear Alert & Reset to Custom Focus Duration] ===
}

void updatePomodoro() {
  unsigned long now = millis();

  // === [ADDED: Handle "FOCUS DONE!" Auto-Transition to Break] ===
  if (pomoAlertState == ALERT_FOCUS_DONE) {
    if (now - pomoAlertStartMs >= FOCUS_DONE_BANNER_MS) {
      pomoAlertState = ALERT_NONE;
      pomoIsBreak    = true;
      pomoRemaining  = breakDurationSec;
      pomoRunning    = true;
      lastPomoTick   = now;
    }
    return;
  }

  // Hold "BREAK DONE!" banner until user taps sensor or resets from Web UI
  if (pomoAlertState == ALERT_BREAK_DONE) {
    return;
  }
  // === [END: Handle "FOCUS DONE!" Auto-Transition to Break] ===

  if (!pomoRunning) return;

  if (now - lastPomoTick >= 1000) {
    lastPomoTick = now;
    if (pomoRemaining > 0) {
      pomoRemaining--;
    } else {
      // === [ADDED: Auto-Wake OLED & Trigger Visual Flash Banner] ===
      wakeScreenNow();
      showingBootQR = false;
      currentPage   = PAGE_POMODORO;

      if (!pomoIsBreak) {
        pomoCompleted++;
        prefs.putInt("pomoCount", pomoCompleted); // Saved to NVS Flash
        pomoRunning      = false;
        pomoAlertState   = ALERT_FOCUS_DONE;
        pomoAlertStartMs = now;
      } else {
        pomoRunning      = false;
        pomoAlertState   = ALERT_BREAK_DONE;
        pomoAlertStartMs = now;
      }
      // === [END: Auto-Wake OLED & Trigger Visual Flash Banner] ===
    }
  }
}

void drawPomodoroPage() {
  // === [ADDED: Render 4-Flash Inverted "FOCUS DONE!" / "BREAK DONE!" Banner] ===
  if (pomoAlertState != ALERT_NONE) {
    unsigned long elapsed = millis() - pomoAlertStartMs;
    bool inverted = (elapsed < POMO_FLASH_DURATION_MS) && (((elapsed / 200) % 2) == 0);

    uint16_t fg = inverted ? SH110X_BLACK : SH110X_WHITE;
    if (inverted) {
      display.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SH110X_WHITE);
    }

    display.setTextColor(fg);
    display.setFont(&FreeSansBold9pt7b);
    const char* title = (pomoAlertState == ALERT_FOCUS_DONE) ? "FOCUS DONE!" : "BREAK DONE!";
    int16_t x1, y1; uint16_t w, h;
    display.getTextBounds(title, 0, 0, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - (int)w) / 2 - x1, 28);
    display.print(title);

    display.setFont(NULL);
    if (pomoAlertState == ALERT_FOCUS_DONE) {
      String line1 = "Break: " + String(breakDurationSec / 60) + " min";
      String line2 = "Starting soon...";
      display.setCursor((SCREEN_WIDTH - line1.length() * 6) / 2, 39);
      display.print(line1);
      display.setCursor((SCREEN_WIDTH - line2.length() * 6) / 2, 51);
      display.print(line2);
    } else {
      String line1 = "Great job!";
      String line2 = "Tap to continue";
      display.setCursor((SCREEN_WIDTH - line1.length() * 6) / 2, 39);
      display.print(line1);
      display.setCursor((SCREEN_WIDTH - line2.length() * 6) / 2, 51);
      display.print(line2);
    }

    display.setTextColor(SH110X_WHITE);
    return;
  }
  // === [END: Render 4-Flash Inverted "FOCUS DONE!" / "BREAK DONE!" Banner] ===

  display.fillRect(0, 0, 128, 14, SH110X_WHITE);
  display.setFont(NULL);
  display.setTextColor(SH110X_BLACK);
  display.setCursor(4, 3);
  display.print(pomoIsBreak ? "BREAK" : "FOCUS");
  display.setCursor(82, 3);
  display.print("DONE:");
  display.print(pomoCompleted);
  display.setTextColor(SH110X_WHITE);

  int mins = pomoRemaining / 60;
  int secs = pomoRemaining % 60;
  char buf[6];
  sprintf(buf, "%02d:%02d", mins, secs);

  display.setFont(&FreeSansBold18pt7b);
  int16_t x1, y1; uint16_t w, h;
  display.getTextBounds(buf, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 46);
  display.print(buf);

  display.setFont(NULL);
  // === [ADDED: Updated Hint for Long-Press Start/Pause] ===
  const char* hint = pomoRunning ? "RUNNING" : "START IN WEB UI";
  display.setCursor((SCREEN_WIDTH - strlen(hint) * 6) / 2, 54);
  display.print(hint);
  // === [END: Updated Hint for Long-Press Start/Pause] ===
}

#endif
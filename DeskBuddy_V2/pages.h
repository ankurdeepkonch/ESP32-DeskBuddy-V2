#ifndef PAGES_H
#define PAGES_H

#include <Fonts/FreeSansBold18pt7b.h>
// === [ADDED: Font for Bot Nickname & Built-in ESP32 QR Engine] ===
#include <Fonts/FreeSansBold12pt7b.h>
#include <qrcode.h>
// === [END: Font for Bot Nickname & Built-in ESP32 QR Engine] ===
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include "config.h"
#include "bitmaps.h"
#include "time.h"

void drawClockPage() {
  struct tm t;
  time_t now;
  time(&now);
  if (now < 100000 || !getLocalTime(&t, 50)) {
    display.setFont(NULL);
    display.setTextColor(SH110X_WHITE);
    display.setCursor(24, 24);
    display.print(WiFi.status() == WL_CONNECTED ? "Syncing time..." : "No WiFi");
    return;
  }

  String ampm = (t.tm_hour >= 12) ? "PM" : "AM";
  int h12 = t.tm_hour % 12;
  if (h12 == 0) h12 = 12;

  display.setTextColor(SH110X_WHITE);
  display.setFont(&FreeSansBold18pt7b);
  char timeStr[6];
  sprintf(timeStr, "%02d:%02d", h12, t.tm_min);
  int16_t x1, y1; uint16_t w, h;
  display.getTextBounds(timeStr, 0, 0, &x1, &y1, &w, &h);

  int gap = 4, ampmW = 12;
  int startX = max(0, (int)(SCREEN_WIDTH - (w + gap + ampmW)) / 2);
  display.setCursor(startX, 40);
  display.print(timeStr);

  display.setFont(NULL);
  display.setCursor(startX + w + gap, 32);
  display.print(ampm);

  display.setFont(&FreeSans9pt7b);
  char dateStr[20];
  strftime(dateStr, sizeof(dateStr), "%a, %b %d", &t);
  display.getTextBounds(dateStr, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 60);
  display.print(dateStr);
}

void drawWeatherPage() {
  display.setTextColor(SH110X_WHITE);
  if (WiFi.status() != WL_CONNECTED) {
    display.setFont(NULL);
    display.setCursor(40, 26);
    display.print("No WiFi");
    return;
  }

  display.drawBitmap(96, 0, getBigIcon(weatherMain), 32, 32, SH110X_WHITE);
  // === [UPDATED: Smaller Font for City Name to Clear Weather Icon] ===
  display.setFont(NULL);
  String c = String(CITY); c.toUpperCase();
  if (c.length() > 14) c = c.substring(0, 13) + ".";
  display.setCursor(0, 4);
  display.print(c);
  // === [END: Smaller Font for City Name] ===

  display.setFont(&FreeSansBold18pt7b);
  int tempInt = (int)temperature;
  display.setCursor(0, 46);
  display.print(tempInt);

  int16_t x1, y1; uint16_t w, h;
  display.getTextBounds(String(tempInt).c_str(), 0, 46, &x1, &y1, &w, &h);
  display.fillCircle(x1 + w + 5, 24, 4, SH110X_WHITE);

  display.setFont(NULL);
  display.drawBitmap(88, 32, bmp_tiny_drop, 8, 8, SH110X_WHITE);
  display.setCursor(100, 32); display.print(humidity); display.print("%");
  display.setCursor(88, 43);  display.print("~"); display.print((int)feelsLike); display.print("C");
  display.drawLine(0, 51, 128, 51, SH110X_WHITE);
  display.setCursor(0, 54);   display.print(weatherDesc);
}

void drawWorldClockPage() {
  display.fillRect(0, 0, 128, 16, SH110X_WHITE);
  display.setFont(NULL);
  display.setTextColor(SH110X_BLACK);
  display.setCursor(32, 4); display.print("WORLD CLOCK");
  display.setTextColor(SH110X_WHITE);

  time_t now; time(&now);
  if (now < 100000) {
    display.setCursor(28, 34);
    display.print(WiFi.status() == WL_CONNECTED ? "Syncing..." : "No WiFi");
    return;
  }

  time_t indiaEpoch  = now + (5 * 3600) + (30 * 60);
  time_t sydneyEpoch = now + (11 * 3600);
  struct tm indiaTm, sydneyTm;
  gmtime_r(&indiaEpoch, &indiaTm);
  gmtime_r(&sydneyEpoch, &sydneyTm);

  display.drawLine(64, 18, 64, 58, SH110X_WHITE);
  display.setCursor(16, 22); display.print("INDIA");
  display.setFont(&FreeSansBold9pt7b);
  char iStr[10]; sprintf(iStr, "%02d:%02d", indiaTm.tm_hour, indiaTm.tm_min);
  display.setCursor(5, 48); display.print(iStr);

  display.setFont(NULL);
  display.setCursor(78, 22); display.print("SYDNEY");
  display.setFont(&FreeSansBold9pt7b);
  char sStr[10]; sprintf(sStr, "%02d:%02d", sydneyTm.tm_hour, sydneyTm.tm_min);
  display.setCursor(69, 48); display.print(sStr);
}

void drawForecastPage() {
  display.fillRect(0, 0, 128, 16, SH110X_WHITE);
  display.setFont(NULL);
  display.setTextColor(SH110X_BLACK);
  display.setCursor(20, 4); display.print("3-DAY FORECAST");
  display.setTextColor(SH110X_WHITE);

  display.drawLine(42, 16, 42, 62, SH110X_WHITE);
  display.drawLine(85, 16, 85, 62, SH110X_WHITE);

  for (int i = 0; i < 3; i++) {
    int cx = (i * 43) + 21;
    display.setFont(NULL);
    String d = fcast[i].dayName;
    display.setCursor(cx - (d.length() * 3), 20);
    display.print(d);
    display.drawBitmap(cx - 8, 28, getMiniIcon(fcast[i].iconType), 16, 16, SH110X_WHITE);

    display.setFont(&FreeSansBold9pt7b);
    int16_t x1, y1; uint16_t w, h;
    String tStr = String(fcast[i].temp);
    display.getTextBounds(tStr.c_str(), 0, 0, &x1, &y1, &w, &h);
    display.setCursor(cx - (w / 2) - 2, 58);
    display.print(tStr);
    display.fillCircle(cx + (w / 2) + 1, 50, 2, SH110X_WHITE);
  }
}

void drawMessagePage() {
  display.fillRect(0, 0, 128, 14, SH110X_WHITE);
  display.setFont(NULL);
  display.setTextColor(SH110X_BLACK);
  display.setCursor(customMessage.length() > 0 ? 34 : 38, 3);
  display.print(customMessage.length() > 0 ? "MESSAGE" : "DAILY QUOTE");
  display.setTextColor(SH110X_WHITE);

  display.setCursor(2, 22);
  display.setTextWrap(true);
  if (customMessage.length() > 0) {
    display.print(customMessage);
  } else {
    int idx = (millis() / 15000) % NUM_QUOTES;
    display.print(QUOTES[idx]);
  }
}

// === [ADDED: Boot QR Code Screen using Built-in ESP32 esp_qrcode] ===
static uint8_t cachedQrSize = 0;
static uint8_t cachedQrGrid[29][29];

void cacheBootQrCallback(esp_qrcode_handle_t qrcode) {
  int sz = esp_qrcode_get_size(qrcode);
  if (sz > 29) sz = 29;
  cachedQrSize = (uint8_t)sz;
  for (int y = 0; y < sz; y++) {
    for (int x = 0; x < sz; x++) {
      cachedQrGrid[y][x] = esp_qrcode_get_module(qrcode, x, y) ? 1 : 0;
    }
  }
}

void drawBootQRPage() {
  static String cachedIp = "";

  String ipStr = WiFi.localIP().toString();
  if (ipStr != cachedIp || cachedQrSize == 0) {
    cachedIp = ipStr;
    String url = "http://" + ipStr + "/";
    esp_qrcode_config_t cfg = ESP_QRCODE_CONFIG_DEFAULT();
    cfg.display_func        = cacheBootQrCallback;
    cfg.max_qrcode_version  = 3;
    cfg.qrcode_ecc_level    = ESP_QRCODE_ECC_LOW;
    esp_qrcode_generate(&cfg, url.c_str());
  }

  // 1. Solid lit white box = quiet zone border for reliable phone scanning
  display.fillRect(1, 1, 62, 62, SH110X_WHITE);

  // 2. Inverted QR modules (black dots on lit white) centered inside the box
  if (cachedQrSize > 0) {
    int scale    = (cachedQrSize <= 29) ? 2 : 1;
    int qrPx     = cachedQrSize * scale;
    int qrStartX = 1 + (62 - qrPx) / 2;
    int qrStartY = 1 + (62 - qrPx) / 2;

    for (int y = 0; y < cachedQrSize; y++) {
      for (int x = 0; x < cachedQrSize; x++) {
        if (cachedQrGrid[y][x]) {
          display.fillRect(qrStartX + (x * scale), qrStartY + (y * scale), scale, scale, SH110X_BLACK);
        }
      }
    }
  }

  // 3. Right-hand info panel: label, split IP address, and tap instruction
  display.setFont(NULL);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(74, 4);  display.print("SCAN QR");
  display.setCursor(71, 14); display.print("WEB CTRL");
  display.drawLine(66, 24, 126, 24, SH110X_WHITE);

  int firstDot  = ipStr.indexOf('.');
  int secondDot = ipStr.indexOf('.', firstDot + 1);
  if (secondDot > 0) {
    String ipTop = ipStr.substring(0, secondDot + 1);
    String ipBot = ipStr.substring(secondDot + 1);
    display.setCursor(68, 29); display.print(ipTop);
    display.setCursor(68, 39); display.print(ipBot);
  } else {
    display.setCursor(68, 34); display.print(ipStr);
  }

  display.setCursor(69, 53); display.print("Tap:Start");
}
// === [END: Boot QR Code Screen using Built-in ESP32 esp_qrcode] ===

void playBootAnimation() {
  display.setTextColor(SH110X_WHITE);
  for (int r = 0; r < 80; r += 5) {
    display.clearDisplay();
    display.fillCircle(64, 32, r, SH110X_WHITE);
    display.display(); delay(10);
  }
  for (int r = 0; r < 80; r += 5) {
    display.clearDisplay();
    display.fillCircle(64, 32, 80, SH110X_WHITE);
    display.fillCircle(64, 32, r, SH110X_BLACK);
    display.display(); delay(10);
  }

  // === [ADDED: "Hello, I am <BOT_NAME>" Auto-Fitted Boot Greeting] ===
  display.clearDisplay();
  int16_t x1, y1; uint16_t w, h;

  // Top line: "Hello, I am" in smooth 9pt font
  display.setFont(&FreeSans9pt7b);
  const char* intro = "Hello, I am";
  display.getTextBounds(intro, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - (int)w) / 2 - x1, 22);
  display.print(intro);

  // Main line: Nickname (auto-scales down if nickname is long)
  String nameText = String(BOT_NAME);
  display.setFont(&FreeSansBold12pt7b);
  display.getTextBounds(nameText.c_str(), 0, 0, &x1, &y1, &w, &h);
  if (w > 120) {
    display.setFont(&FreeSansBold9pt7b);
    display.getTextBounds(nameText.c_str(), 0, 0, &x1, &y1, &w, &h);
  }
  display.setCursor((SCREEN_WIDTH - (int)w) / 2 - x1, 52);
  display.print(nameText);
  // === [END: "Hello, I am <BOT_NAME>" Auto-Fitted Boot Greeting] ===

  display.display();
  delay(1500);
}

#endif
#ifndef WIFI_WEATHER_H
#define WIFI_WEATHER_H

#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
#include "time.h"
#include "config.h"

void startWiFiConnection() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(true); // Modem sleep enabled to save 250mAh LiPo battery
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  WiFi.setTxPower(WIFI_POWER_5dBm);
  lastWifiTryMs = millis();
}

void syncTimeWithNTP() {
  configTime(0, 0, NTP_SERVER);
  setenv("TZ", TZ_STRING, 1);
  tzset();
  timeSynced = true;
}

void fetchWeatherAndForecast() {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.setTimeout(5000);

  String url = String("http://api.openweathermap.org/data/2.5/weather?q=") +
               CITY + "," + COUNTRY_CODE + "&appid=" + API_KEY + "&units=metric";
  http.begin(url);
  int httpCode = http.GET();
  if (httpCode == 200) {
    JSONVar obj = JSON.parse(http.getString());
    if (JSON.typeof(obj) != "undefined") {
      temperature = (double)obj["main"]["temp"];
      feelsLike   = (double)obj["main"]["feels_like"];
      humidity    = (int)obj["main"]["humidity"];
      weatherMain = (const char*)obj["weather"][0]["main"];
      weatherDesc = (const char*)obj["weather"][0]["description"];
      if (weatherDesc.length() > 0) weatherDesc[0] = toupper(weatherDesc[0]);
      weatherFetched = true;
    }
  }
  http.end();

  String fUrl = String("http://api.openweathermap.org/data/2.5/forecast?q=") +
                CITY + "," + COUNTRY_CODE + "&appid=" + API_KEY + "&units=metric";
  http.begin(fUrl);
  if (http.GET() == 200) {
    JSONVar fo = JSON.parse(http.getString());
    if (JSON.typeof(fo) != "undefined" && fo["list"].length() > 23) {
      struct tm t;
      int today = getLocalTime(&t, 100) ? t.tm_wday : 0;
      const char* days[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
      int indices[3] = {7, 15, 23};
      for (int i = 0; i < 3; i++) {
        fcast[i].temp     = (int)(double)fo["list"][indices[i]]["main"]["temp"];
        fcast[i].iconType = (const char*)fo["list"][indices[i]]["weather"][0]["main"];
        fcast[i].dayName  = days[(today + i + 1) % 7];
      }
    }
  }
  http.end();
  lastWeatherMs = millis();
}

void maintainNetwork() {
  unsigned long now = millis();
  if (WiFi.status() == WL_CONNECTED) {
    if (!timeSynced) syncTimeWithNTP();
    if (!weatherFetched || (now - lastWeatherMs >= WEATHER_INTERVAL_MS)) {
      fetchWeatherAndForecast();
    }
  } else if (now - lastWifiTryMs >= WIFI_RETRY_MS) {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    WiFi.setTxPower(WIFI_POWER_5dBm);
    lastWifiTryMs = now;
  }
}

#endif
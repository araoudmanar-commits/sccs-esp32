#include <WiFi.h>
#include <HTTPClient.h>
#include "config.h"
#include "cloud.h"

static const char* SSID = "Wokwi-GUEST";
static const char* PASSWORD = "";
static const char* API_KEY = "VOTRE_CLE";

static unsigned long lastSend = 0;
static unsigned long lastRetry = 0;

void cloudBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD, 6);  // n'attend pas la connexion
  lastRetry = millis();
}

void cloudUpdate(const SensorData& data, const Status& status) {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastRetry >= WIFI_RETRY) {
      lastRetry = millis();
      WiFi.disconnect();
      WiFi.begin(SSID, PASSWORD, 6);
    }
    return;
  }

  if (millis() - lastSend < SEND_INTERVAL) return;
  if (isnan(data.storageTemp) || isnan(data.ambientTemp) || isnan(data.humidity))
    return;
  lastSend = millis();

  String url = "http://api.thingspeak.com/update?api_key=";
  url += API_KEY;
  url += "&field1=" + String(data.storageTemp, 2);
  url += "&field2=" + String(data.ambientTemp, 2);
  url += "&field3=" + String(data.humidity, 2);
  url += "&field4=" + String(data.flame ? 1 : 0);
  url += "&field5=" + String(data.doorOpen ? 1 : 0);
  url += "&field6=" + String(status.cooling ? 1 : 0);
  url += "&field7=" + String(status.state == ALARM ? 1 : 0);

  HTTPClient http;
  http.setConnectTimeout(2000);
  http.setTimeout(2000);
  http.begin(url);
  int code = http.GET();
  Serial.printf("ThingSpeak HTTP %d\n", code);
  http.end();
}
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>
#include "config.h"
#include "sensors.h"

static OneWire oneWire(DS_PIN);
static DallasTemperature ds18b20(&oneWire);
static DHT dht(DHT_PIN, DHT22);
static SensorData data = {NAN, NAN, NAN, false, false};
static unsigned long lastRead = 0;

void sensorsBegin() {
  pinMode(FLAME_DO, INPUT_PULLUP);
  pinMode(DOOR_PIN, INPUT_PULLUP);
  dht.begin();
  ds18b20.begin();
  ds18b20.setWaitForConversion(false);
  ds18b20.requestTemperatures();
  lastRead = millis();
}

void sensorsUpdate() {
  // Boutons : LOW = appuye
  data.doorOpen = digitalRead(DOOR_PIN) == LOW;
  data.flame = digitalRead(FLAME_DO) == LOW;

  if (millis() - lastRead < READ_INTERVAL) return;
  lastRead = millis();

  float t = ds18b20.getTempCByIndex(0);
  data.storageTemp = (t == DEVICE_DISCONNECTED_C) ? NAN : t;
  ds18b20.requestTemperatures();

  data.ambientTemp = dht.readTemperature();
  data.humidity = dht.readHumidity();
}

const SensorData& sensorsData() {
  return data;
}
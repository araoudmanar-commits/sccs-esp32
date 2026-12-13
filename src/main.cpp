#include <Arduino.h>
#include "sensors.h"
#include "controller.h"
#include "alarm.h"
#include "display.h"
#include "cloud.h"

void setup() {
  Serial.begin(115200);
  alarmBegin();
  displayBegin();
  sensorsBegin();
  cloudBegin();
}

void loop() {
  sensorsUpdate();
  const SensorData& data = sensorsData();
  controllerUpdate(data);
  const Status& status = controllerStatus();
  alarmUpdate(status);
  displayUpdate(data, status);
  cloudUpdate(data, status);
}
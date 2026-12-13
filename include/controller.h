#pragma once
#include "sensors.h"

enum SystemState { NORMAL, COOLING, DOOR_OPEN, ALARM };

struct Status {
  SystemState state;
  bool cooling;
  bool tempAlarm;
  bool doorAlarm;
  bool sensorFault;
};

void controllerUpdate(const SensorData& data);
const Status& controllerStatus();
const char* stateName(SystemState state);
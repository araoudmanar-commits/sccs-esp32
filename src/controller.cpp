#include "config.h"
#include "controller.h"

static Status status = {NORMAL, false, false, false, false};
static bool doorTiming = false;
static unsigned long doorOpenStart = 0;
static bool started = false;

void controllerUpdate(const SensorData& data) {
  float t = data.storageTemp;
  if (!isnan(t)) started = true;
  // Defaut capteur : ignore avant la premiere mesure
  status.sensorFault = isnan(t) && (started || millis() > 3000);

  if (!isnan(t)) {
    // Hysteresis du refroidissement
    if (t > COOLING_ON_TEMP) status.cooling = true;
    else if (t <= COOLING_OFF_TEMP) status.cooling = false;
    // Hysteresis de l'alarme temperature
    if (t > ALARM_ON_TEMP) status.tempAlarm = true;
    else if (t <= ALARM_OFF_TEMP) status.tempAlarm = false;
  }

  if (data.doorOpen) {
    if (!doorTiming) {
      doorTiming = true;
      doorOpenStart = millis();
    }
    if (millis() - doorOpenStart >= DOOR_DELAY) status.doorAlarm = true;
  } else {
    doorTiming = false;
    status.doorAlarm = false;
  }

  if (status.tempAlarm || status.doorAlarm || status.sensorFault || data.flame)
    status.state = ALARM;
  else if (data.doorOpen) status.state = DOOR_OPEN;
  else if (status.cooling) status.state = COOLING;
  else status.state = NORMAL;
}

const Status& controllerStatus() {
  return status;
}

const char* stateName(SystemState state) {
  switch (state) {
    case COOLING: return "FROID";
    case DOOR_OPEN: return "PORTE";
    case ALARM: return "ALARME";
    default: return "NORMAL";
  }
}
#pragma once

struct SensorData {
  float storageTemp;
  float ambientTemp;
  float humidity;
  bool flame;
  bool doorOpen;
};

void sensorsBegin();
void sensorsUpdate();
const SensorData& sensorsData();
#pragma once
#include <Arduino.h>

// Broches
const int DS_PIN = 4, DHT_PIN = 15;
const int FLAME_DO = 27, DOOR_PIN = 26;
const int RELAY_PIN = 23, BUZZER_PIN = 25;
const int LED_YELLOW = 18, LED_GREEN = 19, LED_RED = 5;

// Seuils (parametres du scenario)
const float COOLING_ON_TEMP = 6.0;   // demarrage du froid
const float COOLING_OFF_TEMP = 4.0;  // arret du froid
const float ALARM_ON_TEMP = 8.0;
const float ALARM_OFF_TEMP = 7.0;

// Temporisations (ms)
const unsigned long DOOR_DELAY = 30000;
const unsigned long READ_INTERVAL = 1000;
const unsigned long DISPLAY_INTERVAL = 500;
const unsigned long LOG_INTERVAL = 2000;
const unsigned long SEND_INTERVAL = 20000;
const unsigned long WIFI_RETRY = 10000;
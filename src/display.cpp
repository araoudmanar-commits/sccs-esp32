#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "display.h"

static LiquidCrystal_I2C lcd(0x27, 16, 2);
static unsigned long lastDisplay = 0;
static unsigned long lastLog = 0;

static void printLine(int row, const char* text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", text);  // efface les anciens caracteres
  lcd.setCursor(0, row);
  lcd.print(line);
}

void displayBegin() {
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  printLine(0, "SCCS SYSTEM");
  printLine(1, "Initialisation");
}

void displayUpdate(const SensorData& data, const Status& status) {
  if (millis() - lastDisplay < DISPLAY_INTERVAL) return;
  lastDisplay = millis();

  char text[32];
  snprintf(text, sizeof(text), "T:%.1f%cC %s", data.storageTemp, 223,
           stateName(status.state));
  printLine(0, text);

  if (data.flame) printLine(1, "! FLAMME");
  else if (status.sensorFault) printLine(1, "! CAPTEUR T");
  else if (status.tempAlarm) printLine(1, "! TEMP HAUTE");
  else if (status.doorAlarm) printLine(1, "! PORTE OUVERTE");
  else {
    snprintf(text, sizeof(text), "Amb:%.1f H:%.0f%%", data.ambientTemp,
             data.humidity);
    printLine(1, text);
  }

  if (millis() - lastLog >= LOG_INTERVAL) {
    lastLog = millis();
    Serial.printf("T=%.1f Amb=%.1f H=%.0f Porte=%d Flamme=%d Froid=%d Etat=%s\n",
                  data.storageTemp, data.ambientTemp, data.humidity,
                  data.doorOpen, data.flame, status.cooling,
                  stateName(status.state));
  }
}
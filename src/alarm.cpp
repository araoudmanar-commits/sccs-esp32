#include "config.h"
#include "alarm.h"

static bool buzzing = false;

void alarmBegin() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
}

void alarmUpdate(const Status& status) {
  bool alarm = status.state == ALARM;

  digitalWrite(RELAY_PIN, status.cooling);

  // Une seule LED : rouge > jaune > vert
  digitalWrite(LED_RED, alarm);
  digitalWrite(LED_YELLOW, !alarm && status.cooling);
  digitalWrite(LED_GREEN, !alarm && !status.cooling);

  if (alarm != buzzing) {
    buzzing = alarm;
    if (buzzing) tone(BUZZER_PIN, 2000);
    else noTone(BUZZER_PIN);
  }
}
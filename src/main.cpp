/*
 *  Alarm clock with DS1302 RTC, 7-segment and ATMega328
 */

#include "Arduino.h"
#include "RTC.h"

// RTC Pin definitions
#define CE 4   // Pulled down
#define IO 3   // Pulled down
#define SCLK 2 // Pulled down

unsigned char data_buf;

void setup() { rtc_init({CE, IO, SCLK}); }

void loop() {
  rtc_set_WP(1);
  delay(1);
  rtc_set_WP(0);
  delay(1);
}

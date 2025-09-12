/*
 *  Alarm clock with DS1302 RTC, 7-segment and ATMega328
 */

#include "Arduino.h"
#include "HardwareSerial.h"
#include "RTC.h"

// RTC Pin definitions
#define CE 2   // Pulled down
#define IO 3   // Pulled down
#define SCLK 4 // Pulled down

unsigned char data_buf;
struct date_time time;
struct date_time curr_time = {0, 50, 22, 5, 12, 9, 2025};

void setup() {
  rtc_init({CE, IO, SCLK});
  rtc_set_date(&curr_time);
  rtc_set_time(&curr_time);

  Serial.begin(9600);
}

void loop() {
  rtc_get_date(&time);
  rtc_get_time(&time);

  Serial.println("----------");

  Serial.println("Date: ");
  Serial.print(time.year);
  Serial.print("-");
  Serial.print(time.month);
  Serial.print("-");
  Serial.println(time.date);

  Serial.print("Day: ");
  Serial.println(time.weekday);
  Serial.println("----------");
  Serial.println("");

  Serial.println("Time: ");
  Serial.print(time.hours);
  Serial.print(":");
  Serial.print(time.minutes);
  Serial.print(":");
  Serial.println(time.seconds);

  delay(1);
}

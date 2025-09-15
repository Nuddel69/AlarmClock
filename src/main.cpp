/*
 *  Alarm clock with DS1302 RTC, 7-segment and ATMega328
 */

#include "Arduino.h"
#include "HardwareSerial.h"
#include "RTC.h"
#include "Register.h"

// RTC Pin definitions
#define CE 6   // Pulled down
#define IO 7   // Pulled down
#define SCLK 8 // Pulled down

// Register Pin definitions
#define RCLK 3
#define RDAT 2
#define RCLS 4
#define RLA 5

unsigned char data_buf;
struct date_time time;
struct date_time curr_time = {0, 50, 22, 5, 12, 9, 2025};
struct Register reg = {RDAT, RCLK, RCLS, RLA};

void setup() {
  rtc_init({CE, IO, SCLK});
  rtc_set_date(&curr_time);
  rtc_set_time(&curr_time);

  Register_init(&reg);
  Register_clear(&reg);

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
  Register_push_byte(&reg, 0x55);
  delay(200);
  Register_push_byte(&reg, 0xaa);
  delay(200);

  delay(1);
}

/*
 *  Alarm clock with DS1302 RTC, 7-segment and ATMega328
 */

#include "Arduino.h"
#include "HardwareSerial.h"
#include "RTC.h"
#include "Register.h"
#include "SegmentedDigit.h"

// RTC Pin definitions
#define CE 10   // Chip enable
#define IO 11   // Two-way data pin
#define SCLK 12 // Clock pin

// Register Pin definitions
#define RCLK1 4 // Register 1 clock
#define RDAT1 2 // Register 1 data in
#define RCLS1 5 // Register 1 clear
#define RLA1 3  // Register 1 latch

#define RCLK2 8 // Register 2 clock
#define RDAT2 6 // Register 2 data in
#define RCLS2 9 // Register 2 clear
#define RLA2 7  // Register 2 latch

// Trigger pins
#define BTN <pin>    // Time set push button pin
#define ENCA <pin>   // Rotary encoder pin A
#define ENCB <pin>   // Rotary encoder pin B
#define ENCBTN <pin> // Rotary encoder btn pin

unsigned char data_buf;
struct date_time time;
struct date_time curr_time = {0, 50, 22, 5, 12, 9, 2025};
struct Register hourReg = {RDAT1, RCLK1, RCLS1, RLA1};
struct Register minReg = {RDAT2, RCLK2, RCLS2, RLA2};

void setup() {
  rtc_init({CE, IO, SCLK});
  rtc_set_datetime(&curr_time);

  Register_init(&minReg);

  Serial.begin(9600);
}

void loop() {
  rtc_get_datetime(&time);

  Register_push_byte(&minReg, 0x55);
  delay(200);
  Register_push_byte(&minReg, 0xaa);
  delay(200);

  digits_set(
      &minReg,
      (unsigned int[]){(curr_time.minutes / 10), (curr_time.minutes % 10)}, 2);
  digits_set(&hourReg,
             (unsigned int[]){(curr_time.hours / 10), (curr_time.hours % 10)},
             2);

  delay(1);
}

void date_log(date_time *time) {
  Serial.println("----------");

  Serial.println("Date: ");
  Serial.print(time->year);
  Serial.print("-");
  Serial.print(time->month);
  Serial.print("-");
  Serial.println(time->date);

  Serial.print("Day: ");
  Serial.println(time->weekday);
  Serial.println("----------");
  Serial.println("");

  Serial.println("Time: ");
  Serial.print(time->hours);
  Serial.print(":");
  Serial.print(time->minutes);
  Serial.print(":");
  Serial.println(time->seconds);
}

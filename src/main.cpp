/*
 *  Alarm clock with RTC, 7-segment and ATMega328
 */

#include "Arduino.h"

// RTC Pin definitions
#define CE 4    // Pulled down
#define IO 3    // Pulled down
#define SCLK 2  // Pulled down

// RTC Command bytes
void send_command(unsigned char data);
void register_read(unsigned char reg, unsigned char *data);
void register_write(unsigned char reg, unsigned char data);

unsigned char data_buf;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(CE, OUTPUT);
  pinMode(SCLK, OUTPUT);
  pinMode(IO, OUTPUT);
  digitalWrite(CE, LOW);

}

void loop() {
  // send_command('\x83');
  register_read('\x8F', &data_buf);
  register_write('\x8E', '\x00');
  delay(1);
  register_read('\x8F', &data_buf);
  register_write('\x8E', '\x80');
  delay(1);
}

void send_command(unsigned char data)
{
  pinMode(IO, OUTPUT);

  digitalWrite(SCLK, LOW);
  digitalWrite(IO, LOW);
  digitalWrite(CE, HIGH);

  for (int i = 0; i < 8; i++)
  {
  digitalWrite(SCLK, LOW);
  digitalWrite(IO, (data & (1 << i)));
  digitalWrite(SCLK, HIGH);
  }
}

void register_read(unsigned char reg, unsigned char *data){
  *data = 0;
  send_command((reg | 1));

  pinMode(IO, INPUT);

  for (int i = 0; i < 8; i++)
  {
  digitalWrite(SCLK, LOW);
  *data |= digitalRead(IO) & (1 << i);
  digitalWrite(SCLK, HIGH);
  }

  digitalWrite(SCLK, LOW);
  digitalWrite(IO, LOW);
  digitalWrite(CE, LOW);
}

void register_write(unsigned char reg, unsigned char data){
  send_command((reg & ~(1)));

  pinMode(IO, OUTPUT);

  for (int i = 0; i < 8; i++)
  {
  digitalWrite(SCLK, LOW);
  digitalWrite(IO, (data & (1 << i)));
  digitalWrite(SCLK, HIGH);
  }

  digitalWrite(SCLK, LOW);
  digitalWrite(IO, LOW);
  digitalWrite(CE, LOW);
}

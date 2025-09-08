#include "RTC.h"
#include "Arduino.h"

#define _REG_SECONDS 0x80
#define _REG_MINUTES 0x82
#define _REG_HOURS 0x84
#define _REG_DATE 0x86
#define _REG_MONTH 0x88
#define _REG_DAY 0x8A
#define _REG_YEAR 0x8C
#define _REG_CONTROL 0x8E
#define _REG_TRICKLE_CHARGE 0x90

_rtc_config _config = {0, 0, 0};

static void _send_byte(unsigned char data) {

  pinMode(_config.io, OUTPUT);

  digitalWrite(_config.clk, LOW);
  digitalWrite(_config.io, LOW);
  digitalWrite(_config.chip_enable, HIGH);

  for (int i = 0; i < 8; i++) {
    digitalWrite(_config.clk, LOW);
    digitalWrite(_config.io, (data & (1 << i)));
    digitalWrite(_config.clk, HIGH);
  }
}

static void _register_read(unsigned char reg, unsigned char *data) {
  *data = 0;
  _send_byte((reg | 1));

  pinMode(_config.io, INPUT);

  for (int i = 0; i < 8; i++) {
    digitalWrite(_config.clk, LOW);
    *data |= digitalRead(_config.io) & (1 << i);
    digitalWrite(_config.clk, HIGH);
  }

  digitalWrite(_config.clk, LOW);
  digitalWrite(_config.io, LOW);
  digitalWrite(_config.chip_enable, LOW);
}

static void _register_write(unsigned char reg, unsigned char data) {
  _send_byte((reg & ~(1)));
  _send_byte(data);

  digitalWrite(_config.clk, LOW);
  digitalWrite(_config.io, LOW);
  digitalWrite(_config.chip_enable, LOW);
}

int rtc_init(_rtc_config config) {
  _config = config;

  pinMode(_config.chip_enable, OUTPUT);
  pinMode(_config.clk, OUTPUT);
  pinMode(_config.io, OUTPUT);
  digitalWrite(_config.chip_enable, LOW);
  digitalWrite(_config.clk, LOW);
  digitalWrite(_config.io, LOW);

  return rtc_set_WP(false);
}

int rtc_ready(void) {
  unsigned char status = 0x80;
  _register_read(_REG_CONTROL, &status);
  return (status == 0x80);
}

int rtc_set_WP(bool state) {
  unsigned char status;
  _register_write(_REG_CONTROL, (state & (0x80)));
  _register_read(_REG_CONTROL, &status);
  return !(status == (state & 0x80));
}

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
    *data |= digitalRead(_config.io) << i;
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
  _register_write(_REG_CONTROL, ((state << 7) & (0x80)));
  _register_read(_REG_CONTROL, &status);
  return !(status == ((state << 7) & 0x80));
}

int rtc_set_date(struct date_time *date) {
  if (rtc_ready()) {
    return RTC_ERR_WP;
  }

  _register_write(_REG_DAY, (date->weekday)); // Write day

  _register_write(_REG_DATE,
                  (((date->date / 10) << 4) | (date->date % 10))); // Write date

  _register_write(_REG_MONTH, (((date->month / 10) << 4) |
                               (date->month % 10))); // Write month

  _register_write(_REG_YEAR,
                  ((((date->year - 2000) / 10) << 4) |
                   ((date->year - 2000) % 10))); // Write year - this is dumb...

  return RTC_SUCCESS;
}

int rtc_get_date(struct date_time *date) {
  unsigned char buffer;

  _register_read(_REG_DAY, &buffer);
  date->weekday = (int)(buffer & 0x07);

  _register_read(_REG_DATE, &buffer);
  date->date = ((int)((buffer & (3 << 4)) >> 4) * 10) + (int)(buffer & 0x0F);

  _register_read(_REG_MONTH, &buffer);
  date->month = ((int)((buffer & (1 << 4)) >> 4) * 10) + (int)(buffer & 0x0F);

  _register_read(_REG_YEAR, &buffer);
  date->year =
      (((int)((buffer & 0xF0) >> 4) * 10) + (int)(buffer & 0x0F)) + 2000;

  return RTC_SUCCESS;
}

int rtc_get_time(struct date_time *time) {

  unsigned char buffer;

  _register_read(_REG_SECONDS, &buffer);
  time->seconds = ((int)((buffer & 0x70) >> 4) * 10) + (int)(buffer & 0x0F);

  _register_read(_REG_MINUTES, &buffer);
  time->minutes = ((int)((buffer & 0x70) >> 4) * 10) + (int)(buffer & 0x0F);

  _register_read(_REG_HOURS, &buffer);
  time->hours = ((int)((buffer & (3 << 4)) >> 4) * 10) + (int)(buffer & 0x0F);

  return RTC_SUCCESS;
}

int rtc_set_time(struct date_time *time) {
  if (rtc_ready()) {
    return RTC_ERR_WP;
  }

  _register_write(
      _REG_SECONDS,
      ((time->seconds / 10) << 4) |
          (time->seconds % 10)); // Write seconds and disable clock halt

  _register_write(_REG_MINUTES,
                  ((time->minutes / 10) << 4) |
                      (time->minutes % 10)); // Write minutes

  _register_write(_REG_HOURS,
                  (((time->hours / 10) << 4) |
                   (time->hours % 10))); // Write hours in 24h format

  return RTC_SUCCESS;
}

int rtc_get_datetime(struct date_time *time) {
  int status = 0;

  status = rtc_get_date(time);
  if (status) {
    return status;
  }

  status = rtc_get_time(time);
  if (status) {
    return status;
  }

  return status;
}

#ifndef INCLUDE_RTC_RTC_H_
#define INCLUDE_RTC_RTC_H_

struct _rtc_config {
  int chip_enable;
  int io;
  int clk;
};

int rtc_init(_rtc_config config);
int rtc_ready(void);
int rtc_set_WP(bool state);

#endif // INCLUDE_RTC_RTC_H_

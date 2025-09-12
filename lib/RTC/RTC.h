#ifndef INCLUDE_RTC_RTC_H_
#define INCLUDE_RTC_RTC_H_

// Return codes
#define RTC_ERR_WP 1  // Attempted write with WRITE PROTECT enabled
#define RTC_SUCCESS 0 // READ/WRITE success
// #define RTC_ERR_
// #define RTC_ERR_

struct _rtc_config {
  int chip_enable;
  int io;
  int clk;
};

struct date_time {
  // Time
  unsigned int seconds;
  unsigned int minutes;
  unsigned int hours; // Only 24 hour mode

  // Date
  unsigned int weekday; // Weekday, beginning at Monday
  unsigned int date;
  unsigned int month;
  unsigned int year;
};

int rtc_init(_rtc_config config);
int rtc_ready(void);
int rtc_set_WP(bool state);

////##########################////
/// Fetching the time and date ///
////##########################////

/*!
 * \brief Get the time.
 * \param[in] time date_time structure for the result.
 * \return Status code.
 */
int rtc_get_time(struct date_time *time);

/*!
 * \brief Get the date.
 * \param[in] date date_time structure for the result.
 * \return Status code.
 */
int rtc_get_date(struct date_time *date);

/*!
 * \brief Get both the time and date, overriding the entire struct.
 * \param[in] time date_time structure for the result.
 * \return Status code.
 */
int rtc_get_datetime(struct date_time *time);

////#########################////
/// Setting the time and date ///
////#########################////

/*!
 * \brief Set the time.
 * \param[in] time date_time structure containing the time.
 * \return Status code.
 */
int rtc_set_time(struct date_time *time);

/*!
 * \brief Set the date.
 * \param[in] date date_time structure containing the date.
 * \return Status code.
 */
int rtc_set_date(struct date_time *date);

/*!
 * \brief Set both the time and date.
 * \param[in] time date_time structure containing the target time and date.
 * \return Status code.
 */
int rtc_set_datetime(struct date_time *time);

/*!
 * \brief Toggle between the 12 and 24 hour modes.
 * \return Status code.
 */
int rtc_toggle_24(struct date_time *time);

#endif // INCLUDE_RTC_RTC_H_

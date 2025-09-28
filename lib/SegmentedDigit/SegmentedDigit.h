#ifndef INCLUDE_SEGMENTEDDIGIT_SEGMENTEDDIGIT_H_
#define INCLUDE_SEGMENTEDDIGIT_SEGMENTEDDIGIT_H_

#include "Register.h"

struct digit_mappings {
  unsigned char digits[10]; // Array mapping the byte stored at indexes to its
                            // respective digit
};

/*!
 * \brief Initialises all digits to zero.
 * \param[in] reg Register the digit(s) are connected to.
 * \param[in] map Data structure containing the mappings between byte and digit.
 */
void digitInit(Register *reg, digit_mappings *map);

/*!
 * \brief Sets the register values to the required bytes.
 * \param[in] reg Register the digit(s) are connected to.
 * \param[in] data Unspecified array of the bytes to write.
 * \param[in] digits How many bytes are being written.
 */
void digits_set(Register *reg, unsigned int data[], int length);

/*!
 * \brief Clears all the registers and turns of the displays.
 * \param[in] reg The registers to clear.
 */
void digits_clear(Register *reg);

#endif // INCLUDE_SEGMENTEDDIGIT_SEGMENTEDDIGIT_H_

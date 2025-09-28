#include "SegmentedDigit.h"
#include "Arduino.h"
#include "Register.h"

struct digit_mappings _map;

void digitInit(Register *reg, digit_mappings *map) {
  Register_init(reg);
  _map = *map;
}

void digits_set(Register *reg, unsigned int data[], int digits) {
  for (int i = 0; i < digits; i++) {
    Register_push_byte(reg, _map.digits[data[i]]);
  }
}

void digits_clear(Register *reg) { Register_clear(reg); }

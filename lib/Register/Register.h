#ifndef INCLUDE_REGISTER_REGISTER_H_
#define INCLUDE_REGISTER_REGISTER_H_

struct Register {
  int dat;   // Register data in
  int clk;   // Register clock
  int rcls;  // Register clear
  int latch; // Register latch
};

void Register_init(Register *reg);
void Register_push_byte(Register *reg, unsigned char data);
void Register_clear(Register *reg);

#endif // INCLUDE_REGISTER_REGISTER_H_

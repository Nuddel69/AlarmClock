#include "Register.h"
#include "Arduino.h"

void Register_init(Register *reg) {
  pinMode(reg->rcls, OUTPUT);
  pinMode(reg->dat, OUTPUT);
  pinMode(reg->clk, OUTPUT);
  pinMode(reg->latch, OUTPUT);

  digitalWrite(reg->clk, LOW);
  digitalWrite(reg->dat, LOW);
  digitalWrite(reg->latch, LOW);
  digitalWrite(reg->rcls, HIGH);

  Register_clear(reg);
}

void Register_push_byte(Register *reg, unsigned char data) {
  digitalWrite(reg->clk, LOW);
  digitalWrite(reg->dat, LOW);

  for (int i = 0; i < 8; i++) {
    digitalWrite(reg->dat, (data & (1 << i)));
    digitalWrite(reg->clk, HIGH);
    digitalWrite(reg->clk, LOW);
  }

  digitalWrite(reg->dat, LOW);

  digitalWrite(reg->latch, HIGH);
  digitalWrite(reg->latch, LOW);
}

void Register_clear(Register *reg) {
  digitalWrite(reg->rcls, LOW);
  digitalWrite(reg->rcls, HIGH);
}

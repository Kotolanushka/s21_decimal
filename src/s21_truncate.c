
#include <stdint.h>

#include "s21_decimal.h"

static void div10_u96_inplace(int bits[4]) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    uint64_t cur = (rem << 32) | (uint32_t)bits[i];
    uint32_t q = (uint32_t)(cur / 10u);
    rem = (uint32_t)(cur % 10u);
    bits[i] = (int)q;
  }
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  if (result) {
    *result = value;
    int s = s21_get_scale(&value);
    while (s-- > 0) {
      div10_u96_inplace(result->bits);
    }
    result->bits[3] = 0;
    s21_set_sign(result, s21_get_sign(&value));
  }
  return !result;
}

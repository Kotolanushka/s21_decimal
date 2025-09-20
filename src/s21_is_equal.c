#include <stdint.h>

#include "s21_decimal.h"

#define U32 uint32_t

int s21_is_equal(s21_decimal a, s21_decimal b) {
  int result = 0;

  if (!s21_is_zero(&a) || !s21_is_zero(&b)) {
    if (s21_get_sign(&a) == s21_get_sign(&b)) {
      s21_strip_trailing_zeros(&a);
      s21_strip_trailing_zeros(&b);
      result =
          (s21_get_scale(&a) == s21_get_scale(&b) && a.bits[0] == b.bits[0] &&
           a.bits[1] == b.bits[1] && a.bits[2] == b.bits[2]);
    } else
      result = 0;
  } else
    result = 1;
  return result;
}

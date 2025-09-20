
#include <limits.h>

#include "s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  if (!dst) return 1;
  s21_reset_value(dst);

  int neg = (src < 0);

  unsigned int mag;
  if (src == INT_MIN) {
    mag = (unsigned int)INT_MAX + 1u;
    neg = 1;
  } else {
    mag = (unsigned int)(neg ? -src : src);
  }

  dst->bits[0] = (int)mag;
  dst->bits[1] = 0;
  dst->bits[2] = 0;

  s21_set_scale(dst, 0);
  s21_set_sign(dst, neg);

  return 0;
}

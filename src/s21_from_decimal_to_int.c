#include <limits.h>

#include "s21_decimal.h"

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int result = 1;
  s21_decimal t = {{0}};
  if (dst && s21_truncate(src, &t) == 0) {
    int neg = s21_get_sign(&src);
    uint32_t lo = (uint32_t)t.bits[0];
    uint32_t mid = (uint32_t)t.bits[1];
    uint32_t hi = (uint32_t)t.bits[2];
    if (mid == 0u && hi == 0u) {
      if (!neg) {
        if (lo <= (uint32_t)INT_MAX) {
          *dst = (int)lo;
          result = 0;
        }
      } else if (lo <= (uint32_t)INT_MAX + 1u) {
        *dst = (lo == (uint32_t)INT_MAX + 1u) ? INT_MIN : -(int)lo;
        result = 0;
      }
    }
  }
  return result;
}

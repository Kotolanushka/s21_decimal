#include <math.h>

#include "s21_decimal.h"

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (dst) {
    double v = 0.0;
    v += (double)(uint32_t)src.bits[0];
    v += (double)(uint32_t)src.bits[1] * pow(2.0, 32.0);
    v += (double)(uint32_t)src.bits[2] * pow(2.0, 64.0);

    int scale = s21_get_scale(&src);
    if (scale > 0) {
      v /= pow(10.0, (double)scale);
    }

    if (s21_get_sign(&src)) v = -v;

    *dst = (float)v;
  }
  return !dst;
}

#include "s21_decimal.h"

int s21_round(s21_decimal value, s21_decimal *result) {
  if (result) {
    *result = value;
    int s = s21_get_scale(&value);
    if (s) {
      for (int i = 0; i < s; ++i) {
        s21_scale_down_one_banker(result);
      }
      s21_set_scale(result, 0);
    }
  }
  return !result;
}

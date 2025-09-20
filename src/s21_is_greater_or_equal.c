#include "s21_decimal.h"

int s21_is_less(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  // >= эквивалентно !(<)
  return !s21_is_less(a, b);
}

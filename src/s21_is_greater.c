#include "s21_decimal.h"

int s21_is_greater(s21_decimal a, s21_decimal b) {
  // a > b эквивалентно !(a <= b)
  return !s21_is_less_or_equal(a, b);
}

#include "s21_decimal.h"

int s21_sub(s21_decimal a, s21_decimal b, s21_decimal *res) {
  // sub = a + (-b)
  s21_set_sign(&b, !s21_get_sign(&b));
  return s21_add(a, b, res);
}

#include "s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  if (!result) return 1;

  s21_decimal trunced = {{0}};
  int err = s21_truncate(value, &trunced);
  if (err) return err;

  int is_negative = s21_get_sign(&value);
  int had_fraction = !s21_is_equal(value, trunced);

  if (is_negative && had_fraction) {
    s21_decimal one = {{1, 0, 0, 0}};

    return s21_sub(trunced, one, result);
  } else {
    *result = trunced;
    return 0;
  }
}

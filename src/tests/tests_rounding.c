#include "tests.h"

START_TEST(test_rounding_case) {
  s21_decimal d, res;
  int i;

  s21_from_float_to_decimal(3.7f, &d);
  s21_floor(d, &res);
  s21_from_decimal_to_int(res, &i);
  ck_assert_int_eq(i, 3);

  s21_round(d, &res);
  s21_from_decimal_to_int(res, &i);
  ck_assert_int_eq(i, 4);

  s21_truncate(d, &res);
  s21_from_decimal_to_int(res, &i);
  ck_assert_int_eq(i, 3);

  s21_from_float_to_decimal(-2.3f, &d);
  s21_floor(d, &res);
  s21_from_decimal_to_int(res, &i);
  ck_assert_int_eq(i, -3);

  s21_round(d, &res);
  s21_from_decimal_to_int(res, &i);
  ck_assert_int_eq(i, -2);
}
END_TEST

Suite *test_rounding(void) {
  Suite *s = suite_create("s21_round_floor_truncate");
  TCase *tc = tcase_create("round_floor_truncate_TC");
  tcase_add_test(tc, test_rounding_case);
  suite_add_tcase(s, tc);
  return s;
}

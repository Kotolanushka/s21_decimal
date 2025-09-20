#include "tests.h"

START_TEST(test_negate_simple) {
  s21_decimal a, res, expected;
  s21_from_int_to_decimal(5, &a);
  s21_from_int_to_decimal(-5, &expected);
  ck_assert_int_eq(s21_negate(a, &res), 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

Suite *test_negate(void) {
  Suite *s = suite_create("s21_negate");
  TCase *tc = tcase_create("negate");
  tcase_add_test(tc, test_negate_simple);
  suite_add_tcase(s, tc);
  return s;
}

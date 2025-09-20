#include "tests.h"

START_TEST(test_comparison_case) {
  s21_decimal a, b;

  s21_from_int_to_decimal(5, &a);
  s21_from_int_to_decimal(10, &b);
  ck_assert_int_eq(s21_is_less(a, b), 1);
  ck_assert_int_eq(s21_is_greater(b, a), 1);

  s21_from_int_to_decimal(7, &a);
  s21_from_int_to_decimal(7, &b);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);

  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);

  s21_decimal x = {{100, 0, 0, (2 << 16)}};
  s21_decimal y = {{1, 0, 0, 0}};
  ck_assert_int_eq(s21_is_equal(x, y), 1);

  s21_decimal zpos = {{0, 0, 0, 0}};
  s21_decimal zneg = {{0, 0, 0, (5 << 16) | 0x80000000}};
  ck_assert_int_eq(s21_is_equal(zpos, zneg), 1);
}
END_TEST

START_TEST(is_less_mixed_signs_fn) {
  s21_decimal p = {{1, 0, 0, 0}};
  s21_decimal n = {{1, 0, 0, (1u << 31)}};
  ck_assert_int_eq(s21_is_less(n, p), 1);
  ck_assert_int_eq(s21_is_less(p, n), 0);
}
END_TEST

START_TEST(is_less_zero_signed_fn) {
  s21_decimal pz = {{0, 0, 0, 0}};
  s21_decimal nz = {{0, 0, 0, (1u << 31)}};
  ck_assert_int_eq(s21_is_less(pz, nz), 0);
  ck_assert_int_eq(s21_is_less(nz, pz), 0);
}
END_TEST

START_TEST(is_less_diff_scales_equal_value_fn) {
  s21_decimal a = {{1230, 0, 0, 3 << 16}};
  s21_decimal b = {{123, 0, 0, 2 << 16}};
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_less(b, a), 0);
}
END_TEST

Suite *test_comparison(void) {
  Suite *s = suite_create("s21_comparison");

  TCase *tc = tcase_create("comparison_TC");
  tcase_add_test(tc, test_comparison_case);
  tcase_add_test(tc, is_less_mixed_signs_fn);
  tcase_add_test(tc, is_less_zero_signed_fn);
  tcase_add_test(tc, is_less_diff_scales_equal_value_fn);
  suite_add_tcase(s, tc);
  return s;
}

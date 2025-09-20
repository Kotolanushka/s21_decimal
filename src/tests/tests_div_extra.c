#include "tests.h"

START_TEST(div_by_zero) {
  s21_decimal v1 = {{1, 0, 0, 0}};
  s21_decimal v2 = {{0, 0, 0, 0}};
  s21_decimal res = {{0}};
  int ret = s21_div(v1, v2, &res);
  ck_assert_int_eq(ret, 3);
}
END_TEST

START_TEST(div_zero_numerator) {
  s21_decimal v1 = {{0, 0, 0, 0}};
  s21_decimal v2 = {{123, 0, 0, 0}};
  s21_decimal res = {{0}};
  s21_decimal expected = {{0, 0, 0, 0}};
  int ret = s21_div(v1, v2, &res);
  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(div_result_is_zero_neg_sign) {
  s21_decimal v1, v2, res;
  s21_from_int_to_decimal(1, &v1);
  s21_set_scale(&v1, 28);
  s21_from_int_to_decimal(-10, &v2);

  int ret = s21_div(v1, v2, &res);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_is_zero(&res), 1);
  ck_assert_int_eq(s21_get_sign(&res), 0);
}
END_TEST

START_TEST(div_mantissa_overflow_in_loop) {
  s21_decimal v1, v2, res;
  s21_from_int_to_decimal(2, &v1);
  s21_from_int_to_decimal(3, &v2);
  s21_set_scale(&v2, 28);

  int ret = s21_div(v1, v2, &res);

  ck_assert_int_eq(ret, 0);

  float fres;
  s21_from_decimal_to_float(res, &fres);
  ck_assert_float_eq_eps(fres, 0.6666666e28, 1e22);
}
END_TEST

START_TEST(div_scale_adjust_positive_overflow) {
  s21_decimal v1, v2, res;

  s21_from_int_to_decimal(1, &v1);
  s21_set_scale(&v1, 15);
  s21_from_int_to_decimal(7, &v2);

  int ret = s21_div(v1, v2, &res);
  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_get_scale(&res), 28);
}
END_TEST

START_TEST(div_banker_and_add_coverage) {
  s21_decimal v1, v2, res;

  v1.bits[0] = 0xFFFFFFFF;
  v1.bits[1] = 0xFFFFFFFF;
  v1.bits[2] = 0xFFFFFFFF;
  v1.bits[3] = 0;

  s21_from_int_to_decimal(2, &v2);

  int ret = s21_div(v1, v2, &res);
  ck_assert_int_eq(ret, 0);

  s21_decimal expected;
  s21_reset_value(&expected);
  expected.bits[2] = 0x80000000;
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

Suite *test_div_extra(void) {
  Suite *s = suite_create("S21_div_extra_coverage");
  TCase *tc = tcase_create("div_extra_TC");
  tcase_add_test(tc, div_by_zero);
  tcase_add_test(tc, div_zero_numerator);
  tcase_add_test(tc, div_result_is_zero_neg_sign);
  tcase_add_test(tc, div_mantissa_overflow_in_loop);
  tcase_add_test(tc, div_scale_adjust_positive_overflow);
  tcase_add_test(tc, div_banker_and_add_coverage);
  suite_add_tcase(s, tc);
  return s;
}
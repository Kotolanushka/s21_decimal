#include "tests.h"

START_TEST(from_float_simple) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(123.0f, &dec), 0);
}
END_TEST

START_TEST(from_float_negative) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(-123.0f, &dec), 0);
}
END_TEST

START_TEST(from_float_fraction) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(0.125f, &dec), 0);
}
END_TEST

START_TEST(from_float_big) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(1e7f, &dec), 0);
}
END_TEST

START_TEST(from_float_small) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(1e-7f, &dec), 0);
}
END_TEST

START_TEST(from_float_null_dst) {
  ck_assert_int_eq(s21_from_float_to_decimal(1.0f, NULL), 1);
}
END_TEST

START_TEST(from_float_nan) {
  s21_decimal dec;
  float nan_val = 0.0f / 0.0f;
  ck_assert_int_eq(s21_from_float_to_decimal(nan_val, &dec), 1);
}
END_TEST

START_TEST(from_float_inf) {
  s21_decimal dec;
  float inf_val = 1.0f / 0.0f;
  ck_assert_int_eq(s21_from_float_to_decimal(inf_val, &dec), 1);
}
END_TEST

START_TEST(from_float_too_small) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(1e-30f, &dec), 1);
}
END_TEST

START_TEST(from_float_too_big) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(1e30f, &dec), 1);
}
END_TEST

START_TEST(from_float_scale_overflow) {
  s21_decimal dec;
  ck_assert_int_eq(s21_from_float_to_decimal(123456789.123456789f, &dec), 0);
}
END_TEST

START_TEST(from_float_ties_to_even_fn) {
  s21_decimal d;
  float x = 1.2345001f;
  ck_assert_int_eq(s21_from_float_to_decimal(x, &d), 0);
}
END_TEST

START_TEST(from_float_neg_scale_fn) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1234567.0f, &d), 0);
}
END_TEST

START_TEST(from_float_round_carry_to_1e7_fn) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(9.9999995f, &d), 0);
}
END_TEST

START_TEST(from_float_zero_fn) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(0.0f, &d), 0);
  ck_assert_int_eq(s21_from_float_to_decimal(-0.0f, &d), 0);
}
END_TEST

START_TEST(from_float_round_down_lt_half) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.2340001f, &d), 0);
}
END_TEST

START_TEST(from_float_round_up_gt_half) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.2349999f, &d), 0);
}
END_TEST

START_TEST(from_float_tie_even) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.2349995f, &d), 0);
}
END_TEST

START_TEST(from_float_tie_odd) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.2359995f, &d), 0);
}
END_TEST

START_TEST(from_float_scale_gt28_r_gt5) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.234567e-28f, &d), 0);
}
END_TEST

START_TEST(from_float_scale_gt28_r_eq5_even) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.234565e-28f, &d), 0);
}
END_TEST

START_TEST(from_float_scale_gt28_r_eq5_odd) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.234575e-28f, &d), 0);
}
END_TEST

Suite *test_from_float_to_decimal(void) {
  Suite *s = suite_create("s21_from_float_to_decimal");
  TCase *tc = tcase_create("from_float_to_decimal_tc");

  tcase_add_test(tc, from_float_simple);
  tcase_add_test(tc, from_float_negative);
  tcase_add_test(tc, from_float_fraction);
  tcase_add_test(tc, from_float_big);
  tcase_add_test(tc, from_float_small);
  tcase_add_test(tc, from_float_zero_fn);
  tcase_add_test(tc, from_float_null_dst);
  tcase_add_test(tc, from_float_nan);
  tcase_add_test(tc, from_float_inf);
  tcase_add_test(tc, from_float_too_small);
  tcase_add_test(tc, from_float_too_big);
  tcase_add_test(tc, from_float_scale_overflow);
  tcase_add_test(tc, from_float_ties_to_even_fn);
  tcase_add_test(tc, from_float_neg_scale_fn);
  tcase_add_test(tc, from_float_round_carry_to_1e7_fn);
  tcase_add_test(tc, from_float_round_down_lt_half);
  tcase_add_test(tc, from_float_round_up_gt_half);
  tcase_add_test(tc, from_float_tie_even);
  tcase_add_test(tc, from_float_tie_odd);
  tcase_add_test(tc, from_float_scale_gt28_r_gt5);
  tcase_add_test(tc, from_float_scale_gt28_r_eq5_even);
  tcase_add_test(tc, from_float_scale_gt28_r_eq5_odd);

  suite_add_tcase(s, tc);
  return s;
}

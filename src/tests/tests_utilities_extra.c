#include "tests.h"

static s21_decimal mk(unsigned lo, unsigned mid, unsigned hi, int scale,
                      int sign) {
  s21_decimal d = {{(int)lo, (int)mid, (int)hi, 0}};
  s21_set_scale(&d, scale);
  s21_set_sign(&d, sign);
  return d;
}

START_TEST(util_banker_rem_gt5) {
  s21_decimal d = mk(26, 0, 0, 1, 0);
  s21_scale_down_one_banker(&d);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(d.bits[0], 3);
}
END_TEST

START_TEST(util_banker_rem_eq5_even) {
  s21_decimal d = mk(25, 0, 0, 1, 0);
  s21_scale_down_one_banker(&d);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(d.bits[0], 2);
}
END_TEST

START_TEST(util_banker_rem_eq5_odd) {
  s21_decimal d = mk(15, 0, 0, 1, 0);
  s21_scale_down_one_banker(&d);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(d.bits[0], 2);
}
END_TEST

START_TEST(util_scale_up_overflow) {
  s21_decimal max = mk(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  int rc = s21_scale_up_one(&max);
  ck_assert_int_eq(rc, 1);
}
END_TEST

START_TEST(util_scale_up_ok) {
  s21_decimal d = mk(123, 0, 0, 0, 0);
  int rc = s21_scale_up_one(&d);
  ck_assert_int_eq(rc, 0);
  ck_assert_int_eq(s21_get_scale(&d), 1);
  ck_assert_int_eq((unsigned)d.bits[0], 1230u);
}
END_TEST

START_TEST(util_strip_zeros_basic) {
  s21_decimal d = mk(1200, 0, 0, 3, 0);
  s21_strip_trailing_zeros(&d);

  ck_assert_int_eq(s21_get_scale(&d), 1);
  ck_assert_int_eq(d.bits[0], 12);
}
END_TEST

START_TEST(util_strip_zeros_scale0) {
  s21_decimal d = mk(500, 0, 0, 0, 0);
  s21_strip_trailing_zeros(&d);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(d.bits[0], 500);
}
END_TEST

START_TEST(util_strip_zeros_null_safe) {
  s21_strip_trailing_zeros(NULL);
  ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(util_common_scale_grow_ok) {
  s21_decimal a = mk(1, 0, 0, 0, 0);
  s21_decimal b = mk(1, 0, 0, 2, 0);
  s21_to_common_scale(&a, &b);
  ck_assert_int_eq(s21_get_scale(&a), s21_get_scale(&b));

  ck_assert_int_eq(s21_get_scale(&a), 2);
  ck_assert_int_eq(a.bits[0], 100);
  ck_assert_int_eq(b.bits[0], 1);
}
END_TEST

START_TEST(util_common_scale_grow_overflow_then_shrink_other) {
  s21_decimal a = mk(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = mk(123, 0, 0, 2, 0);
  s21_to_common_scale(&a, &b);
  ck_assert_int_eq(s21_get_scale(&a), s21_get_scale(&b));

  ck_assert_int_eq(s21_get_scale(&a), 0);
  ck_assert_int_eq(s21_get_scale(&b), 0);
}
END_TEST

START_TEST(util_common_scale_null_safe) {
  s21_decimal x = mk(1, 0, 0, 0, 0);
  s21_to_common_scale(&x, NULL);
  s21_to_common_scale(NULL, &x);
  ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(util_reset_null_safe) {
  s21_reset_value(NULL);
  ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(util_is_zero_null_safe) { ck_assert_int_eq(s21_is_zero(NULL), 0); }
END_TEST

START_TEST(set_scale_cases_fn) {
  s21_decimal d = {{0, 0, 0, 0}};

  s21_set_scale(&d, 0);
  ck_assert_int_eq(s21_get_scale(&d), 0);

  s21_set_scale(&d, 28);
  ck_assert_int_eq(s21_get_scale(&d), 28);

  s21_set_scale(&d, 17);
  ck_assert_int_eq(s21_get_scale(&d), 17);
}
END_TEST

START_TEST(is_zero_paths_fn) {
  s21_decimal z = (s21_decimal){{0, 0, 0, 0}};
  s21_decimal nz = (s21_decimal){{1, 0, 0, 0}};

  ck_assert_int_eq(s21_is_zero(&z), 1);
  ck_assert_int_eq(s21_is_zero(&nz), 0);
}
END_TEST

Suite *test_utilities_extra(void) {
  Suite *s = suite_create("s21_utilities_extra");
  TCase *tc = tcase_create("utilities_extra_TC");

  tcase_add_test(tc, util_banker_rem_gt5);
  tcase_add_test(tc, util_banker_rem_eq5_even);
  tcase_add_test(tc, util_banker_rem_eq5_odd);
  tcase_add_test(tc, is_zero_paths_fn);

  tcase_add_test(tc, util_scale_up_overflow);
  tcase_add_test(tc, util_scale_up_ok);

  tcase_add_test(tc, util_strip_zeros_basic);
  tcase_add_test(tc, util_strip_zeros_scale0);
  tcase_add_test(tc, util_strip_zeros_null_safe);

  tcase_add_test(tc, util_common_scale_grow_ok);
  tcase_add_test(tc, util_common_scale_grow_overflow_then_shrink_other);
  tcase_add_test(tc, util_common_scale_null_safe);

  tcase_add_test(tc, util_reset_null_safe);
  tcase_add_test(tc, util_is_zero_null_safe);

  tcase_add_test(tc, set_scale_cases_fn);

  suite_add_tcase(s, tc);
  return s;
}

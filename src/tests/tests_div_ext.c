#include "tests.h"

static s21_decimal mk(unsigned lo, unsigned mid, unsigned hi, int scale,
                      int sign) {
  s21_decimal d = {{(int)lo, (int)mid, (int)hi, 0}};
  s21_set_scale(&d, scale);
  s21_set_sign(&d, sign);
  return d;
}

START_TEST(div_by_zero) {
  s21_decimal a = mk(1, 0, 0, 0, 0);
  s21_decimal z = mk(0, 0, 0, 0, 0);
  s21_decimal r = {{0}};
  ck_assert_int_eq(s21_div(a, z, &r), 3);
}
END_TEST

START_TEST(div_fraction_basic) {
  s21_decimal a = mk(1, 0, 0, 0, 0);
  s21_decimal b = mk(8, 0, 0, 0, 0);
  s21_decimal r = {{0}};
  ck_assert_int_eq(s21_div(a, b, &r), 0);
  ck_assert_int_eq(s21_get_scale(&r), 3);
  ck_assert_int_eq(r.bits[0], 125);
}
END_TEST

START_TEST(div_negative_mixed) {
  s21_decimal a = mk(10, 0, 0, 0, 1);
  s21_decimal b = mk(4, 0, 0, 0, 0);
  s21_decimal r = {{0}}, exp = mk(25, 0, 0, 1, 1);
  ck_assert_int_eq(s21_div(a, b, &r), 0);
  ck_assert_int_eq(s21_is_equal(r, exp), 1);
}
END_TEST

START_TEST(div_scale_diff) {
  s21_decimal a = mk(123, 0, 0, 1, 0);
  s21_decimal b = mk(3, 0, 0, 1, 0);
  s21_decimal r = {{0}}, exp = mk(41, 0, 0, 0, 0);
  ck_assert_int_eq(s21_div(a, b, &r), 0);
  ck_assert_int_eq(s21_is_equal(r, exp), 1);
}
END_TEST

START_TEST(div_overflow_positive) {
  s21_decimal max = mk(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal tenth = mk(1, 0, 0, 1, 0);
  s21_decimal r = {{0}};
  int err = s21_div(max, tenth, &r);
  ck_assert_int_eq(err, 1);
}
END_TEST

START_TEST(div_exact_fn) {
  s21_decimal a = {{200, 0, 0, 0}};
  s21_decimal b = {{25, 0, 0, 0}};
  s21_decimal r;
  ck_assert_int_eq(s21_div(a, b, &r), 0);
}

START_TEST(div_tie_even_fn) {
  s21_decimal a = {{15, 0, 0, 0}};
  s21_decimal b = {{2, 0, 0, 0}};
  s21_decimal r;
  ck_assert_int_eq(s21_div(a, b, &r), 0);
}
END_TEST

START_TEST(div_large_scale_reduce_fn) {
  s21_decimal a = {{1, 0, 0, 0}};
  s21_decimal b = {{1, 0, 0, 0}};

  s21_decimal r;
  ck_assert_int_eq(s21_div(a, b, &r), 0);
}
END_TEST

START_TEST(div_tie_even_internal_fn) {
  s21_decimal a = {{5, 0, 0, 1 << 16}};
  s21_decimal b = {{1, 0, 0, 1 << 16}};
  s21_decimal r;
  ck_assert_int_eq(s21_div(a, b, &r), 0);
}
END_TEST

START_TEST(div_tie_odd_internal_fn) {
  s21_decimal a = {{15, 0, 0, 1 << 16}};
  s21_decimal b = {{3, 0, 0, 1 << 16}};
  s21_decimal r;
  ck_assert_int_eq(s21_div(a, b, &r), 0);
}
END_TEST

START_TEST(div_banker_overflow_even_fn) {
  s21_decimal a = mk(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = mk(3, 0, 0, 0, 0);
  s21_decimal r = {{0}};
  ck_assert_int_eq(s21_div(a, b, &r), 0);
}
END_TEST

START_TEST(div_banker_overflow_odd_fn) {
  s21_decimal a = mk(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = mk(9, 0, 0, 0, 0);
  s21_decimal r = {{0}};
  ck_assert_int_eq(s21_div(a, b, &r), 0);
}
END_TEST

Suite *test_div_ext(void) {
  Suite *s = suite_create("s21_div_ext");
  TCase *tc = tcase_create("div_ext");
  tcase_add_test(tc, div_by_zero);
  tcase_add_test(tc, div_fraction_basic);
  tcase_add_test(tc, div_negative_mixed);
  tcase_add_test(tc, div_scale_diff);
  tcase_add_test(tc, div_overflow_positive);
  suite_add_tcase(s, tc);
  tcase_add_test(tc, div_exact_fn);
  tcase_add_test(tc, div_tie_even_fn);
  tcase_add_test(tc, div_large_scale_reduce_fn);
  tcase_add_test(tc, div_tie_even_internal_fn);
  tcase_add_test(tc, div_tie_odd_internal_fn);
  tcase_add_test(tc, div_banker_overflow_even_fn);
  tcase_add_test(tc, div_banker_overflow_odd_fn);
  return s;
}
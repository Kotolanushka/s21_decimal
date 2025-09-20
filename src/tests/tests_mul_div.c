#include "tests.h"

static s21_decimal mk(unsigned lo, unsigned mid, unsigned hi, int scale,
                      int sign) {
  s21_decimal d = {{(int)lo, (int)mid, (int)hi, 0}};
  s21_set_scale(&d, scale);
  s21_set_sign(&d, sign);
  return d;
}

static s21_decimal mk_mant_scale(uint32_t mant, int scale) {
  s21_decimal d = {{0, 0, 0, 0}};
  d.bits[0] = mant;
  d.bits[3] = (uint32_t)(scale & 0xFF) << 16;
  return d;
}

START_TEST(mul_r5_even_fn) {
  s21_decimal a = mk_mant_scale(5, 20);
  s21_decimal b = mk_mant_scale(1, 9);
  s21_decimal r;
  ck_assert_int_eq(s21_mul(a, b, &r), 0);

  ck_assert_int_eq(s21_get_scale(&r), 28);
  ck_assert_int_eq(r.bits[0] | r.bits[1] | r.bits[2], 0u);
}
END_TEST

START_TEST(mul_r5_odd_fn) {
  s21_decimal a = mk_mant_scale(5, 20);
  s21_decimal b = mk_mant_scale(3, 9);
  s21_decimal r;
  ck_assert_int_eq(s21_mul(a, b, &r), 0);
  ck_assert_int_eq(s21_get_scale(&r), 28);
  ck_assert_int_eq(r.bits[0], 2u);
  ck_assert_int_eq(r.bits[1], 0u);
  ck_assert_int_eq(r.bits[2], 0u);
}
END_TEST

START_TEST(test_mul_simple) {
  s21_decimal a, b, res, expected;
  s21_from_int_to_decimal(4, &a);
  s21_from_int_to_decimal(3, &b);
  s21_from_int_to_decimal(12, &expected);
  ck_assert_int_eq(s21_mul(a, b, &res), 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(test_div_simple) {
  s21_decimal a, b, res, expected;
  s21_from_int_to_decimal(12, &a);
  s21_from_int_to_decimal(3, &b);
  s21_from_int_to_decimal(4, &expected);
  ck_assert_int_eq(s21_div(a, b, &res), 0);
  ck_assert_int_eq(s21_is_equal(res, expected), 1);
}
END_TEST

START_TEST(mul_signs) {
  s21_decimal a = mk(3, 0, 0, 0, 1);
  s21_decimal b = mk(2, 0, 0, 0, 0);
  s21_decimal r = {{0}}, exp = mk(6, 0, 0, 0, 1);
  ck_assert_int_eq(s21_mul(a, b, &r), 0);
  ck_assert_int_eq(s21_is_equal(r, exp), 1);
}
END_TEST

START_TEST(mul_overflow_no_scale) {
  s21_decimal max = mk(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal two = mk(2, 0, 0, 0, 0);
  s21_decimal r = {{0}};
  ck_assert_int_eq(s21_mul(max, two, &r), 1);
}
END_TEST

START_TEST(mul_reduce_when_S_gt_28) {
  s21_decimal a = mk(1, 0, 0, 20, 0);
  s21_decimal b = mk(1, 0, 0, 15, 0);
  s21_decimal r = {{0}};
  ck_assert_int_eq(s21_mul(a, b, &r), 0);
  ck_assert_int_eq(s21_get_scale(&r), 28);
  ck_assert_int_eq(r.bits[0] | r.bits[1] | r.bits[2], 0);
}
END_TEST

START_TEST(mul_u192_shrink_branch) {
  s21_decimal a = mk(0, 0, 0x80000000u, 10, 0);
  s21_decimal b = mk(0, 0, 0x80000000u, 10, 0);
  s21_decimal r = {{0}};
  ck_assert_int_eq(s21_mul(a, b, &r), 0);
  ck_assert_int_le(s21_get_scale(&r), 28);
}
END_TEST

Suite *test_mul_div(void) {
  Suite *s = suite_create("s21_mul_div");
  TCase *tc = tcase_create("mul_div");

  tcase_add_test(tc, test_mul_simple);
  tcase_add_test(tc, test_div_simple);
  tcase_add_test(tc, mul_signs);
  tcase_add_test(tc, mul_overflow_no_scale);
  tcase_add_test(tc, mul_reduce_when_S_gt_28);
  tcase_add_test(tc, mul_u192_shrink_branch);
  tcase_add_test(tc, mul_r5_even_fn);
  tcase_add_test(tc, mul_r5_odd_fn);
  suite_add_tcase(s, tc);
  return s;
}

#include "tests.h"

START_TEST(to_float_1) {
  s21_decimal d = {{100, 0, 0, 0}};
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_eps(result, 100.0f, 1e-6f);
}
END_TEST

START_TEST(to_float_2) {
  s21_decimal d = {{42, 0, 0, 0x80000000}};
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_eps(result, -42.0f, 1e-6f);
}
END_TEST

START_TEST(to_float_3) {
  s21_decimal d = {{0, 0, 0, 0}};
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_eps(result, 0.0f, 1e-6f);
}
END_TEST

START_TEST(to_float_4) {
  s21_decimal d = {{1, 0, 0, 1 << 16}};  // 0.1
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_eps(result, 0.1f, 1e-6f);
}
END_TEST

START_TEST(to_float_5) {
  s21_decimal d = {{1, 0, 0, 7 << 16}};  // 1e-7
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_eps(result, 1e-7f, 1e-9f);
}
END_TEST

START_TEST(to_float_6) {
  s21_decimal d = {{1, 0, 0, 28 << 16}};  // 1e-28 (для float это ~0, допустимо
                                          // очень грубое сравнение)
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_eps(result, 1e-28f, 1e-30f);
}
END_TEST

START_TEST(to_float_7) {
  s21_decimal d = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  /* Для огромных чисел у float всего ~7 знаков, ставим широкий eps */
  ck_assert_float_eq_eps(result, 7.9228163e28f, 1e22f);
}
END_TEST

START_TEST(to_float_8) {
  s21_decimal d = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 28 << 16}};
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  /* max / 10^28 ≈ 7.9228163 — это нормально для float */
  ck_assert_float_eq_eps(result, 7.9228163f, 1e-5f);
}
END_TEST

START_TEST(to_float_9) {
  s21_decimal d = {{0, 0, 0, 0x80000000}};
  float result;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_eps(result, -0.0f, 1e-6f);
}
END_TEST

START_TEST(to_float_10) {
  s21_decimal d = {{100, 0, 0, 0}};
  ck_assert_int_eq(s21_from_decimal_to_float(d, NULL), 1);
}
END_TEST

Suite *test_to_float(void) {
  Suite *s = suite_create("S21_to_float");
  TCase *tc = tcase_create("to_float_TC");
  tcase_add_test(tc, to_float_1);
  tcase_add_test(tc, to_float_2);
  tcase_add_test(tc, to_float_3);
  tcase_add_test(tc, to_float_4);
  tcase_add_test(tc, to_float_5);
  tcase_add_test(tc, to_float_6);
  tcase_add_test(tc, to_float_7);
  tcase_add_test(tc, to_float_8);
  tcase_add_test(tc, to_float_9);
  tcase_add_test(tc, to_float_10);
  suite_add_tcase(s, tc);
  return s;
}

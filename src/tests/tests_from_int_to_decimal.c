#include <limits.h>

#include "tests.h"

START_TEST(from_int_1) {
  int src = 0;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], 0);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(s21_get_sign(&d), 0);
}
END_TEST

START_TEST(from_int_2) {
  int src = 1;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], 1);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(s21_get_sign(&d), 0);
}
END_TEST

START_TEST(from_int_3) {
  int src = -1;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], 1);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(s21_get_sign(&d), 1);
}
END_TEST

START_TEST(from_int_4) {
  int src = 123456;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], 123456);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(s21_get_sign(&d), 0);
}
END_TEST

START_TEST(from_int_5) {
  int src = -654321;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], 654321);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(s21_get_sign(&d), 1);
}
END_TEST

START_TEST(from_int_6) {
  int src = INT_MAX;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], INT_MAX);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  ck_assert_int_eq(s21_get_sign(&d), 0);
}
END_TEST

START_TEST(from_int_7) {
  int src = INT_MIN;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_uint_eq((unsigned)d.bits[0], (unsigned)INT_MAX + 1u);
  ck_assert_int_eq(s21_get_sign(&d), 1);
}
END_TEST

START_TEST(from_int_8) {
  int src = 1000000000;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], 1000000000);
  ck_assert_int_eq(s21_get_scale(&d), 0);
}
END_TEST

START_TEST(from_int_9) {
  int src = -1000000000;
  s21_decimal d = {{0}};
  ck_assert_int_eq(s21_from_int_to_decimal(src, &d), 0);
  ck_assert_int_eq(d.bits[0], 1000000000);
  ck_assert_int_eq(s21_get_sign(&d), 1);
}
END_TEST

START_TEST(from_int_10) {
  int err = s21_from_int_to_decimal(0, NULL);
  ck_assert_int_eq(err, 1);
}
END_TEST

Suite *test_from_int(void) {
  Suite *s = suite_create("s21_from_int_to_decimal");
  TCase *tc = tcase_create("from_int_TC");
  tcase_add_test(tc, from_int_1);
  tcase_add_test(tc, from_int_2);
  tcase_add_test(tc, from_int_3);
  tcase_add_test(tc, from_int_4);
  tcase_add_test(tc, from_int_5);
  tcase_add_test(tc, from_int_6);
  tcase_add_test(tc, from_int_7);
  tcase_add_test(tc, from_int_8);
  tcase_add_test(tc, from_int_9);
  tcase_add_test(tc, from_int_10);
  suite_add_tcase(s, tc);
  return s;
}

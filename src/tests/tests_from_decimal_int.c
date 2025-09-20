#include "tests.h"

START_TEST(to_int_1) {
  s21_decimal d = {{100, 0, 0, 0}};
  int result = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, 100);
}
END_TEST

START_TEST(to_int_2) {
  s21_decimal d = {{42, 0, 0, 0x80000000}};
  int result = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, -42);
}
END_TEST

START_TEST(to_int_3) {
  s21_decimal d = {{0, 0, 0, 0}};
  int result = 1234;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(to_int_4) {
  s21_decimal d = {{12345, 0, 0, 3 << 16}};
  int result = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, 12);
}
END_TEST

START_TEST(to_int_5) {
  s21_decimal d = {{1, 0, 0, 6 << 16}};
  int result = -1;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(to_int_6) {
  s21_decimal d = {{123, 0, 0, 2 << 16}};
  int result = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(to_int_7) {
  s21_decimal d = {{0xFFFFFFFF, 0xFFFFFFFF, 0, 0}};
  int result = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 1);
}
END_TEST

START_TEST(to_int_8) {
  s21_decimal d = {{100, 0, 0, 0}};
  int err = s21_from_decimal_to_int(d, NULL);
  ck_assert_int_eq(err, 1);
}
END_TEST

START_TEST(to_int_9) {
  s21_decimal d = {{98765, 0, 0, (3 << 16) | 0x80000000}};
  int result = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, -98);
}
END_TEST

START_TEST(to_int_10) {
  s21_decimal d = {{2147483647, 0, 0, 0}};
  int result = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, 2147483647);
}
END_TEST

Suite *test_to_int(void) {
  Suite *s = suite_create("s21_from_decimal_to_int");
  TCase *tc = tcase_create("to_int_TC");

  tcase_add_test(tc, to_int_1);
  tcase_add_test(tc, to_int_2);
  tcase_add_test(tc, to_int_3);
  tcase_add_test(tc, to_int_4);
  tcase_add_test(tc, to_int_5);
  tcase_add_test(tc, to_int_6);
  tcase_add_test(tc, to_int_7);
  tcase_add_test(tc, to_int_8);
  tcase_add_test(tc, to_int_9);
  tcase_add_test(tc, to_int_10);

  suite_add_tcase(s, tc);
  return s;
}

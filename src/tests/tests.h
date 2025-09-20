#ifndef TESTS_H
#define TESTS_H

#include <check.h>
#include <math.h>
#include <stdio.h>

#include "../s21_decimal.h"

#ifndef ck_assert_float_eq_eps
#define ck_assert_float_eq_eps(actual, expected, eps)                         \
  do {                                                                        \
    float _a = (actual), _e = (expected);                                     \
    float _d = (_a > _e ? _a - _e : _e - _a);                                 \
    ck_assert_msg(_d <= (eps), "float %.9g != %.9g (|diff|=%.9g > eps=%.9g)", \
                  _a, _e, _d, (float)(eps));                                  \
  } while (0)
#endif

Suite *test_to_float(void);
Suite *test_to_int(void);
Suite *test_from_float_to_decimal(void);
Suite *test_from_int(void);
Suite *test_rounding(void);
Suite *test_comparison(void);
Suite *test_add_sub(void);
Suite *test_mul_div(void);
Suite *test_negate(void);
Suite *test_div_ext(void);
Suite *test_div_extra(void);
Suite *test_utilities_extra(void);

#endif

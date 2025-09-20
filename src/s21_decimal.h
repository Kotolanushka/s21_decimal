#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
  int bits[4];
} s21_decimal;

#define S21_SIGN_MASK 0x80000000u
#define S21_SCALE_MASK 0x00FF0000u
#define S21_SCALE_SHIFT 16
#define S21_SCALE_MAX 28

int s21_get_scale(const s21_decimal *d);
void s21_set_scale(s21_decimal *d, int s);
int s21_get_sign(const s21_decimal *d);
void s21_set_sign(s21_decimal *d, int neg);

void s21_reset_value(s21_decimal *d);
int s21_is_zero(const s21_decimal *d);
void s21_strip_trailing_zeros(s21_decimal *d);
void s21_to_common_scale(s21_decimal *a, s21_decimal *b);
void s21_scale_down_one_banker(s21_decimal *d);
int s21_scale_up_one(s21_decimal *d);

void u96_from_dec(const s21_decimal *d, uint32_t a[3]);
void u96_to_dec(const uint32_t a[3], s21_decimal *d);
int u96_is_zero(const uint32_t a[3]);
int u96_cmp(const uint32_t a[3], const uint32_t b[3]);
int u96_add(uint32_t a[3], const uint32_t b[3]);
int u96_sub(uint32_t a[3], const uint32_t b[3]);
uint32_t u96_mul10(uint32_t a[3]);
uint32_t u96_div10(uint32_t a[3]);
void u96_copy(uint32_t dst[3], const uint32_t src[3]);

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_is_less(s21_decimal value1, s21_decimal value2);
int s21_is_less_or_equal(s21_decimal value1, s21_decimal value2);
int s21_is_greater(s21_decimal value1, s21_decimal value2);
int s21_is_greater_or_equal(s21_decimal value1, s21_decimal value2);
int s21_is_equal(s21_decimal value1, s21_decimal value2);
int s21_is_not_equal(s21_decimal value1, s21_decimal value2);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

#endif
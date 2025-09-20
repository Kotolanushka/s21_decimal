#include <stdint.h>
#include <stdio.h>

#include "s21_decimal.h"

#ifndef S21_UNUSED
#if defined(__GNUC__) || defined(__clang__)
#define S21_UNUSED __attribute__((unused))
#else
#define S21_UNUSED
#endif
#endif

typedef uint32_t U32;

static void mul96(const U32 a[3], const U32 b[3], U32 out[6]) {
  for (int i = 0; i < 6; ++i) out[i] = 0u;
  for (int i = 0; i < 3; ++i) {
    uint64_t carry = 0u;
    for (int j = 0; j < 3; ++j) {
      uint64_t cur =
          (uint64_t)out[i + j] + (uint64_t)a[i] * (uint64_t)b[j] + carry;
      out[i + j] = (U32)(cur & 0xFFFFFFFFu);
      carry = cur >> 32;
    }
    out[i + 3] += (U32)carry;
  }
}

static U32 divmod10_uN(U32 *a, int n) {
  uint64_t rem = 0u;
  for (int i = n - 1; i >= 0; --i) {
    uint64_t cur = (rem << 32) | a[i];
    U32 q = (U32)(cur / 10u);
    rem = cur % 10u;
    a[i] = q;
  }
  return (U32)rem;
}

static U32 add_small_uN(U32 *a, int n, U32 add) {
  uint64_t carry = add;
  for (int i = 0; i < n && carry; ++i) {
    uint64_t cur = (uint64_t)a[i] + carry;
    a[i] = (U32)(cur & 0xFFFFFFFFu);
    carry = cur >> 32;
  }
  return (U32)carry;
}

static U32 mod10_copy(const U32 *a, int n) {
  U32 tmp[6];
  for (int i = 0; i < n; ++i) tmp[i] = a[i];
  return divmod10_uN(tmp, n);
}

static int round_div10_uN(U32 *a, int n) {
  int result = 0;
  U32 r = divmod10_uN(a, n);
  if (r > 5) {
    result = add_small_uN(a, n, 1u);
  } else if (5 == r) {
    U32 last_dec_digit = mod10_copy(a, n);
    if (last_dec_digit & 1u) {
      result = add_small_uN(a, n, 1u);
    }
  }
  return result;
}

static int fits_in_96(const U32 a192[6]) {
  return (a192[3] == 0u && a192[4] == 0u && a192[5] == 0u);
}

static void low96_from_192(const U32 a192[6], U32 out96[3]) {
  out96[0] = a192[0];
  out96[1] = a192[1];
  out96[2] = a192[2];
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  result->bits[0] = result->bits[1] = result->bits[2] = result->bits[3] = 0;

  int sign1 = ((unsigned)value_1.bits[3] >> 31) & 1;
  int sign2 = ((unsigned)value_2.bits[3] >> 31) & 1;
  int scale1 = (value_1.bits[3] >> 16) & 0xFF;
  int scale2 = (value_2.bits[3] >> 16) & 0xFF;
  int initial_scale = scale1 + scale2;

  U32 a[3], b[3];
  u96_from_dec(&value_1, a);
  u96_from_dec(&value_2, b);

  U32 prod[6];
  mul96(a, b, prod);

  int scale = initial_scale;

  while (!fits_in_96(prod)) {
    if (scale > 0) {
      (void)round_div10_uN(prod, 6);
      scale -= 1;
    } else if (initial_scale > 0) {
      (void)round_div10_uN(prod, 6);

      initial_scale -= 1;
    } else {
      return (sign1 ^ sign2) ? 2 : 1;
    }
  }

  while (scale > 28) {
    (void)round_div10_uN(prod, 6);
    scale -= 1;
  }

  U32 out96[3];
  low96_from_192(prod, out96);
  u96_to_dec(out96, result);

  result->bits[3] |= (U32)((scale & 0xFF) << 16);
  if ((sign1 ^ sign2) != 0) result->bits[3] |= (1u << 31);

  return 0;
}

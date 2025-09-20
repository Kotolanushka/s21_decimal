#include <stdint.h>
#include <string.h>

#include "s21_decimal.h"

typedef uint32_t U32;
typedef uint64_t U64;

static void bankers_round_after_div10_96(U32 a[3], U32 rem) {
  if (rem > 5u || (rem == 5u && (a[0] & 1u))) {
    U32 one[3] = {1, 0, 0};
    (void)u96_add(a, one);
  }
}

static void strip_trailing_zeros(U32 a[3], int *scale) {
  U32 tmp[3] = {0, 0, 0};
  u96_copy(tmp, a);
  while (*scale > 0 && 0 == u96_div10(tmp)) {
    u96_copy(a, tmp);
    --(*scale);
    u96_copy(tmp, a);
  }
}

static U32 u128_div10(U32 a[4]) {
  U64 rem = 0;
  for (int i = 3; i >= 0; --i) {
    U64 cur = (rem << 32) | a[i];
    a[i] = (U32)(cur / 10u);
    rem = cur % 10u;
  }
  return (U32)rem;
}
static void bankers_round_after_div10_128(U32 a[4], U32 rem) {
  if (rem > 5u || (rem == 5u && (a[0] & 1u))) {
    U64 s = (U64)a[0] + 1u;
    a[0] = (U32)s;
    U64 c = s >> 32;
    if (c) {
      s = (U64)a[1] + 1u;
      a[1] = (U32)s;
      c = s >> 32;
      if (c) {
        s = (U64)a[2] + 1u;
        a[2] = (U32)s;
        c = s >> 32;
        if (c) a[3] += 1u;
      }
    }
  }
}

static void align_scales(U32 ax[3], int *sa, U32 bx[3], int *sb) {
  if (*sa != *sb) {
    if (*sa > *sb) {
      U32 tmp[3];
      u96_copy(tmp, ax);
      u96_copy(ax, bx);
      u96_copy(bx, tmp);
      int ts = *sa;
      *sa = *sb;
      *sb = ts;
    }

    while (*sa < *sb) {
      U32 tmp[3];
      u96_copy(tmp, ax);
      if (u96_mul10(tmp) == 0) {
        u96_copy(ax, tmp);
        ++(*sa);
      } else {
        U32 rem = u96_div10(bx);
        bankers_round_after_div10_96(bx, rem);
        --(*sb);
      }
    }
  }
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  memset(result, 0, sizeof(s21_decimal));

  int scale_a = s21_get_scale(&value_1);
  int scale_b = s21_get_scale(&value_2);
  uint32_t a96[3], b96[3];
  u96_from_dec(&value_1, a96);
  u96_from_dec(&value_2, b96);
  align_scales(a96, &scale_a, b96, &scale_b);

  int sign_a = s21_get_sign(&value_1);
  int sign_b = s21_get_sign(&value_2);

  U32 res96[3] = {0};
  int sign_res = 0;

  if (sign_a == sign_b) {
    u96_copy(res96, a96);
    int carry = u96_add(res96, b96);
    if (carry) {
      if (scale_a == 0) return 1;

      U32 ext[4] = {res96[0], res96[1], res96[2], (U32)carry};
      do {
        if (scale_a == 0) return 1;
        U32 rem = u128_div10(ext);
        bankers_round_after_div10_128(ext, rem);
        --scale_a;
      } while (ext[3] != 0);
      res96[0] = ext[0];
      res96[1] = ext[1];
      res96[2] = ext[2];
    }
    sign_res = sign_a;

  } else {
    int cmp = u96_cmp(a96, b96);
    if (cmp == 0) {
      res96[0] = res96[1] = res96[2] = 0;
      scale_a = 0;
      sign_res = 0;
    } else if (cmp > 0) {
      u96_copy(res96, a96);
      u96_sub(res96, b96);
      sign_res = sign_a;
    } else {
      u96_copy(res96, b96);
      u96_sub(res96, a96);
      sign_res = sign_b;
    }
  }

  strip_trailing_zeros(res96, &scale_a);

  u96_to_dec(res96, result);
  s21_set_scale(result, scale_a);
  s21_set_sign(result, sign_res);
  return 0;
}

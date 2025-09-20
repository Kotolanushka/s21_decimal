#include "s21_decimal.h"

int s21_is_less(s21_decimal a, s21_decimal b) {
  int result = 0;
  if (!s21_is_zero(&a) || !s21_is_zero(&b)) {
    s21_to_common_scale(&a, &b);
    int sa = s21_get_sign(&a);
    int sb = s21_get_sign(&b);
    if (sa == sb) {
      uint32_t A[3], B[3];
      u96_from_dec(&a, A);
      u96_from_dec(&b, B);
      int c = u96_cmp(A, B);
      result = (sa) ? c > 0 : c < 0;
    } else
      result = sa > sb;
  }
  return result;
}

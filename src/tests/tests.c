#include "tests.h"

int main(void) {
  int fail = 0;
  Suite *suites[] = {test_to_float(),
                     test_to_int(),
                     test_from_float_to_decimal(),
                     test_from_int(),
                     test_rounding(),
                     test_comparison(),
                     test_add_sub(),
                     test_mul_div(),
                     test_negate(),
                     test_div_ext(),
                     test_div_extra(),
                     test_utilities_extra(),
                     NULL};

  for (int i = 0; suites[i]; i++) {
    SRunner *sr = srunner_create(suites[i]);
    srunner_set_fork_status(sr, CK_NOFORK);
    srunner_run_all(sr, CK_NORMAL);
    fail += srunner_ntests_failed(sr);
    srunner_free(sr);
  }
  printf("FAILED TESTS: %d\n", fail);
  return fail ? 1 : 0;
}

#include <check.h>
#include "../src/c_matrix.h"
#include <stdio.h>

/* Прототипы */
Suite *test_create_remove_suite(void);
Suite *test_eq_suite(void);
Suite *test_arithmetic_suite(void);
Suite *test_transform_suite(void);
Suite *test_calc_suite(void);

int main(void) {
  int failed = 0;
  SRunner *runner;

  runner = srunner_create(NULL);

  /* ✅ Правильный порядок: runner, затем suite */
  srunner_add_suite(runner, test_create_remove_suite());
  srunner_add_suite(runner, test_eq_suite());
  srunner_add_suite(runner, test_arithmetic_suite());
  srunner_add_suite(runner, test_transform_suite());
  srunner_add_suite(runner, test_calc_suite());
  srunner_set_fork_status(runner, CK_NOFORK);
  srunner_run_all(runner, CK_NORMAL);
  failed = srunner_ntests_failed(runner);
  srunner_free(runner);

  return (failed == 0) ? 0 : 1;
}
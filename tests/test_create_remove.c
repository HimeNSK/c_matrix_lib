#include <check.h>

#include "../src/c_matrix.h"

START_TEST(test_create_normal_3x3) {
  c_matrix A = {0};
  int result = c_create_matrix(3, 3, &A);

  ck_assert_int_eq(result, OK);
  ck_assert_int_eq(A.rows, 3);
  ck_assert_int_eq(A.columns, 3);
  ck_assert_ptr_nonnull(A.matrix);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_normal_1x1) {
  c_matrix A = {0};
  int result = c_create_matrix(1, 1, &A);

  ck_assert_int_eq(result, OK);
  ck_assert_ptr_nonnull(A.matrix);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_create_invalid_size_zero) {
  c_matrix A = {0};
  int result = c_create_matrix(0, 5, &A);

  ck_assert_int_eq(result, ERROR);
}
END_TEST

START_TEST(test_create_invalid_negative) {
  c_matrix A = {0};
  int result = c_create_matrix(-3, 3, &A);

  ck_assert_int_eq(result, ERROR);
}
END_TEST

START_TEST(test_create_null_pointer) {
  int result = c_create_matrix(3, 3, NULL);

  ck_assert_int_eq(result, ERROR);
}
END_TEST

START_TEST(test_create_large_matrix) {
  c_matrix A = {0};
  int result = c_create_matrix(100, 100, &A);

  ck_assert_int_eq(result, OK);
  ck_assert_int_eq(A.rows, 100);
  ck_assert_int_eq(A.columns, 100);
  ck_assert_ptr_nonnull(A.matrix);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_remove_normal) {
  c_matrix A = {0};
  c_create_matrix(3, 3, &A);

  c_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(test_remove_null) { c_remove_matrix(NULL); }
END_TEST

START_TEST(test_remove_twice) {
  c_matrix A = {0};
  c_create_matrix(2, 2, &A);

  c_remove_matrix(&A);
  c_remove_matrix(&A);

  ck_assert_ptr_null(A.matrix);
}
END_TEST

Suite *test_create_remove_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Create / Remove");

  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_create_normal_3x3);
  tcase_add_test(tc_core, test_create_normal_1x1);
  tcase_add_test(tc_core, test_create_invalid_size_zero);
  tcase_add_test(tc_core, test_create_invalid_negative);
  tcase_add_test(tc_core, test_create_null_pointer);
  tcase_add_test(tc_core, test_create_large_matrix);
  tcase_add_test(tc_core, test_remove_normal);
  tcase_add_test(tc_core, test_remove_null);
  tcase_add_test(tc_core, test_remove_twice);

  suite_add_tcase(s, tc_core);

  return s;
}
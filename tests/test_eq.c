#include <check.h>
#include <math.h>

#include "../src/c_matrix.h"

START_TEST(test_eq_equal_3x3) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(3, 3, &A);
  c_create_matrix(3, 3, &B);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i + j;
      B.matrix[i][j] = i + j;
    }
  }

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, SUCCESS);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_equal_1x1) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(1, 1, &A);
  c_create_matrix(1, 1, &B);

  A.matrix[0][0] = 42.123456;
  B.matrix[0][0] = 42.123456;

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, SUCCESS);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_equal_large) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(10, 10, &A);
  c_create_matrix(10, 10, &B);

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      double val = (i * 0.1) + (j * 0.01);
      A.matrix[i][j] = val;
      B.matrix[i][j] = val;
    }
  }

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, SUCCESS);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_within_epsilon) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.123456499;
  B.matrix[0][0] = 1.123456501;

  A.matrix[0][1] = B.matrix[0][1] = 2.0;
  A.matrix[1][0] = B.matrix[1][0] = 3.0;
  A.matrix[1][1] = B.matrix[1][1] = 4.0;

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, SUCCESS);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_different_values) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  B.matrix[0][0] = 1.000001;

  A.matrix[0][1] = B.matrix[0][1] = 2.0;
  A.matrix[1][0] = B.matrix[1][0] = 3.0;
  A.matrix[1][1] = B.matrix[1][1] = 4.0;

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, FAILURE);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_different_sizes) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(2, 3, &A);
  c_create_matrix(3, 2, &B);

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, FAILURE);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_beyond_epsilon) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(1, 1, &A);
  c_create_matrix(1, 1, &B);

  A.matrix[0][0] = 1.123456;
  B.matrix[0][0] = 1.123457;

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, FAILURE);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_one_element_differs) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(3, 3, &A);
  c_create_matrix(3, 3, &B);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = 5.0;
      B.matrix[i][j] = 5.0;
    }
  }

  B.matrix[1][1] = 5.001;

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, FAILURE);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_null_a) {
  c_matrix B = {0};
  c_create_matrix(2, 2, &B);

  int result = c_eq_matrix(NULL, &B);
  ck_assert_int_eq(result, FAILURE);

  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_null_b) {
  c_matrix A = {0};
  c_create_matrix(2, 2, &A);

  int result = c_eq_matrix(&A, NULL);
  ck_assert_int_eq(result, FAILURE);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_eq_both_null) {
  int result = c_eq_matrix(NULL, NULL);
  ck_assert_int_eq(result, FAILURE);
}
END_TEST

START_TEST(test_eq_zero_matrices) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, SUCCESS);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_negative_values) {
  c_matrix A = {0}, B = {0};
  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  A.matrix[0][0] = -1.5;
  B.matrix[0][0] = -1.5;

  A.matrix[0][1] = -2.123456;
  B.matrix[0][1] = -2.123456;

  A.matrix[1][0] = B.matrix[1][0] = 3.0;
  A.matrix[1][1] = B.matrix[1][1] = -4.999;

  int result = c_eq_matrix(&A, &B);
  ck_assert_int_eq(result, SUCCESS);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

Suite *test_eq_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Eq Matrix");

  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_eq_equal_3x3);
  tcase_add_test(tc_core, test_eq_equal_1x1);
  tcase_add_test(tc_core, test_eq_equal_large);
  tcase_add_test(tc_core, test_eq_within_epsilon);
  tcase_add_test(tc_core, test_eq_different_values);
  tcase_add_test(tc_core, test_eq_different_sizes);
  tcase_add_test(tc_core, test_eq_beyond_epsilon);
  tcase_add_test(tc_core, test_eq_one_element_differs);
  tcase_add_test(tc_core, test_eq_null_a);
  tcase_add_test(tc_core, test_eq_null_b);
  tcase_add_test(tc_core, test_eq_both_null);
  tcase_add_test(tc_core, test_eq_zero_matrices);
  tcase_add_test(tc_core, test_eq_negative_values);

  suite_add_tcase(s, tc_core);

  return s;
}
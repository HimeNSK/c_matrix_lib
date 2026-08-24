/**
 * @file test_transform.c
 * @brief Тесты для функции c_transpose
 */

#include <check.h>

#include "../src/c_matrix.h"

START_TEST(test_transpose_normal_2x3) {
  /* Пример из задания:
       1 4           1 2 3
     A=2 5   →  A^T = 4 5 6
       3 6
  */
  c_matrix A = {0}, R = {0};

  c_create_matrix(2, 3, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;

  int status = c_transpose(&A, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 2);

  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 5.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], 3.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][1], 6.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_transpose_square_3x3) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(3, 3, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  int status = c_transpose(&A, &R);
  ck_assert_int_eq(status, OK);

  /* Диагональ не меняется */
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 5.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][2], 9.0, 1e-6);

  /* Остальные элементы меняются местами */
  ck_assert_double_eq_tol(R.matrix[0][1], 4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][2], 7.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], 3.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_transpose_1x1) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(1, 1, &A);
  A.matrix[0][0] = 42.0;

  int status = c_transpose(&A, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(R.rows, 1);
  ck_assert_int_eq(R.columns, 1);
  ck_assert_double_eq_tol(R.matrix[0][0], 42.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_transpose_null) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(2, 2, &A);

  ck_assert_int_eq(c_transpose(NULL, &R), ERROR);
  ck_assert_int_eq(c_transpose(&A, NULL), ERROR);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_transpose_row_to_column) {
  /* Строка становится столбцом */
  c_matrix A = {0}, R = {0};

  c_create_matrix(1, 4, &A); /* строка 1×4 */

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[0][3] = 4;

  int status = c_transpose(&A, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(R.rows, 4); /* столбец 4×1 */
  ck_assert_int_eq(R.columns, 1);

  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], 3.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][0], 4.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

Suite *test_transform_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Transform");

  tc_core = tcase_create("Transpose");
  tcase_add_test(tc_core, test_transpose_normal_2x3);
  tcase_add_test(tc_core, test_transpose_square_3x3);
  tcase_add_test(tc_core, test_transpose_1x1);
  tcase_add_test(tc_core, test_transpose_null);
  tcase_add_test(tc_core, test_transpose_row_to_column);

  suite_add_tcase(s, tc_core);

  return s;
}
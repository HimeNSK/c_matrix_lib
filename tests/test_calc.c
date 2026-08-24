#include <check.h>
#include <math.h>

#include "../src/c_matrix.h"

START_TEST(test_det_1x1) {
  c_matrix A = {0};
  double det = 0.0;

  c_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  int status = c_determinant(&A, &det);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(det, 5.0, 1e-6);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_det_2x2) {
  c_matrix A = {0};
  double det = 0.0;

  c_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int status = c_determinant(&A, &det);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(det, -2.0, 1e-6);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_det_3x3_from_task) {
  c_matrix A = {0};
  double det = 0.0;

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

  int status = c_determinant(&A, &det);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(det, 0.0, 1e-6);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_det_3x3_nonzero) {
  c_matrix A = {0};
  double det = 0.0;

  c_create_matrix(3, 3, &A);

  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = -3;

  int status = c_determinant(&A, &det);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(det, -1.0, 1e-6);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_det_identity) {
  c_matrix A = {0};
  double det = 0.0;

  c_create_matrix(4, 4, &A);

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  int status = c_determinant(&A, &det);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(det, 1.0, 1e-6);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_det_not_square) {
  c_matrix A = {0};
  double det = 0.0;

  c_create_matrix(2, 3, &A);

  int status = c_determinant(&A, &det);
  ck_assert_int_eq(status, CALC_ERROR);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_det_null) {
  double det = 0.0;
  ck_assert_int_eq(c_determinant(NULL, &det), ERROR);
}
END_TEST

START_TEST(test_complements_3x3) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(3, 3, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 1;

  int status = c_calc_complements(&A, &R);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 10.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][2], -20.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], -14.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][2], 8.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], -8.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][1], -2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][2], 4.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_complements_1x1_error) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  int status = c_calc_complements(&A, &R);
  ck_assert_int_eq(status, CALC_ERROR);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_complements_not_square) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(2, 3, &A);

  int status = c_calc_complements(&A, &R);
  ck_assert_int_eq(status, CALC_ERROR);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_3x3_from_task) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(3, 3, &A);

  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = -3;

  int status = c_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], -1.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][2], 1.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -38.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 41.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][2], -34.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], 27.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][1], -29.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][2], 24.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_identity) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(3, 3, &A);

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = (i == j) ? 1.0 : 0.0;

  int status = c_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, OK);

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      ck_assert_double_eq_tol(R.matrix[i][j], (i == j) ? 1.0 : 0.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_det_zero) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(3, 3, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;
  A.matrix[2][2] = 9;

  int status = c_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, CALC_ERROR);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_2x2) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  int status = c_inverse_matrix(&A, &R);
  ck_assert_int_eq(status, OK);

  ck_assert_double_eq_tol(R.matrix[0][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 1.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 1.5, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], -0.5, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_inverse_null) {
  c_matrix R = {0};
  ck_assert_int_eq(c_inverse_matrix(NULL, &R), ERROR);
}
END_TEST

Suite *test_calc_suite(void) {
  Suite *s;
  TCase *tc_det, *tc_compl, *tc_inv;

  s = suite_create("Calc");

  tc_det = tcase_create("Determinant");
  tcase_add_test(tc_det, test_det_1x1);
  tcase_add_test(tc_det, test_det_2x2);
  tcase_add_test(tc_det, test_det_3x3_from_task);
  tcase_add_test(tc_det, test_det_3x3_nonzero);
  tcase_add_test(tc_det, test_det_identity);
  tcase_add_test(tc_det, test_det_not_square);
  tcase_add_test(tc_det, test_det_null);
  suite_add_tcase(s, tc_det);

  tc_compl = tcase_create("Complements");
  tcase_add_test(tc_compl, test_complements_3x3);
  tcase_add_test(tc_compl, test_complements_1x1_error);
  tcase_add_test(tc_compl, test_complements_not_square);
  suite_add_tcase(s, tc_compl);

  tc_inv = tcase_create("Inverse");
  tcase_add_test(tc_inv, test_inverse_3x3_from_task);
  tcase_add_test(tc_inv, test_inverse_identity);
  tcase_add_test(tc_inv, test_inverse_det_zero);
  tcase_add_test(tc_inv, test_inverse_2x2);
  tcase_add_test(tc_inv, test_inverse_null);
  suite_add_tcase(s, tc_inv);

  return s;
}
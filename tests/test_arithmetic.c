#include <check.h>
#include <math.h>

#include "../src/c_matrix.h"

static void fill_matrix(c_matrix *m, int rows, int cols, double start_val) {
  c_create_matrix(rows, cols, m);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      m->matrix[i][j] = start_val + i * cols + j;
    }
  }
}

static void matrices_almost_equal(c_matrix *A, c_matrix *B) {
  ck_assert_int_eq(A->rows, B->rows);
  ck_assert_int_eq(A->columns, B->columns);

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      ck_assert(fabs(A->matrix[i][j] - B->matrix[i][j]) < EPSILON);
    }
  }
}

START_TEST(test_sum_normal_2x2) {
  c_matrix A = {0}, B = {0}, R = {0}, expected = {0};

  fill_matrix(&A, 2, 2, 1.0);
  fill_matrix(&B, 2, 2, 5.0);

  c_create_matrix(2, 2, &expected);
  expected.matrix[0][0] = 6;
  expected.matrix[0][1] = 8;
  expected.matrix[1][0] = 10;
  expected.matrix[1][1] = 12;

  int status = c_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(status, OK);
  matrices_almost_equal(&R, &expected);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
  c_remove_matrix(&R);
  c_remove_matrix(&expected);
}
END_TEST

START_TEST(test_sum_normal_3x3) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(3, 3, &A);
  c_create_matrix(3, 3, &B);

  double vals_a[3][3] = {{1, 2, 3}, {0, 4, 5}, {0, 0, 6}};
  double vals_b[3][3] = {{1, 0, 0}, {2, 0, 0}, {3, 4, 1}};
  double exp_vals[3][3] = {{2, 2, 3}, {2, 4, 5}, {3, 4, 7}};

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = vals_a[i][j];
      B.matrix[i][j] = vals_b[i][j];
    }

  int status = c_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(status, OK);

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      ck_assert_double_eq_tol(R.matrix[i][j], exp_vals[i][j], 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_sum_invalid_sizes) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(2, 3, &A);
  c_create_matrix(3, 2, &B);

  int status = c_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(status, CALC_ERROR);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_null_pointer) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  int status = c_sum_matrix(&A, NULL, &R);
  ck_assert_int_eq(status, ERROR);

  status = c_sum_matrix(NULL, &B, &R);
  ck_assert_int_eq(status, ERROR);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_fractional_numbers) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  A.matrix[0][0] = 0.1;
  A.matrix[0][1] = 0.2;
  A.matrix[1][0] = 0.3;
  A.matrix[1][1] = 0.4;

  B.matrix[0][0] = 0.5;
  B.matrix[0][1] = 0.6;
  B.matrix[1][0] = 0.7;
  B.matrix[1][1] = 0.8;

  int status = c_sum_matrix(&A, &B, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.6, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 1.2, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_sub_normal_2x2) {
  c_matrix A = {0}, B = {0}, R = {0}, expected = {0};

  fill_matrix(&A, 2, 2, 10.0);
  fill_matrix(&B, 2, 2, 1.0);

  c_create_matrix(2, 2, &expected);
  expected.matrix[0][0] = 9;
  expected.matrix[0][1] = 9;
  expected.matrix[1][0] = 9;
  expected.matrix[1][1] = 9;

  int status = c_sub_matrix(&A, &B, &R);
  ck_assert_int_eq(status, OK);
  matrices_almost_equal(&R, &expected);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
  c_remove_matrix(&R);
  c_remove_matrix(&expected);
}
END_TEST

START_TEST(test_sub_result_negative) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  B.matrix[0][0] = 5.0;

  int status = c_sub_matrix(&A, &B, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], -4.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_sub_invalid_sizes) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(3, 3, &A);
  c_create_matrix(2, 2, &B);

  int status = c_sub_matrix(&A, &B, &R);
  ck_assert_int_eq(status, CALC_ERROR);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_null_matrix) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(2, 2, &A);

  int status = c_sub_matrix(&A, NULL, &R);
  ck_assert_int_eq(status, ERROR);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_mult_number_positive) {
  c_matrix A = {0}, R = {0};

  fill_matrix(&A, 2, 2, 1.0);

  int status = c_mult_number(&A, 2.0, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 6.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 8.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_negative) {
  c_matrix A = {0}, R = {0};

  fill_matrix(&A, 2, 2, 2.0);

  int status = c_mult_number(&A, -3.0, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], -6.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], -15.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_zero) {
  c_matrix A = {0}, R = {0};

  fill_matrix(&A, 3, 3, 100.0);

  int status = c_mult_number(&A, 0.0, &R);
  ck_assert_int_eq(status, OK);

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      ck_assert_double_eq_tol(R.matrix[i][j], 0.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_fractional) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(1, 1, &A);
  A.matrix[0][0] = 3.0;

  int status = c_mult_number(&A, 0.5, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.5, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_number_null) {
  c_matrix A = {0}, R = {0};

  c_create_matrix(2, 2, &A);

  int status = c_mult_number(NULL, 2.0, &R);
  ck_assert_int_eq(status, ERROR);

  status = c_mult_number(&A, 2.0, NULL);
  ck_assert_int_eq(status, ERROR);

  c_remove_matrix(&A);
}
END_TEST

START_TEST(test_mult_normal_2x3_3x2) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(2, 3, &A);
  c_create_matrix(3, 2, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[0][2] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 3;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = -1;
  B.matrix[1][0] = 2;
  B.matrix[1][1] = 3;
  B.matrix[2][0] = 1;
  B.matrix[2][1] = 4;

  int status = c_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(R.rows, 2);
  ck_assert_int_eq(R.columns, 2);

  ck_assert_double_eq_tol(R.matrix[0][0], 11.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 19.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 15.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 25.0, 1e-6);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_incompatible_sizes) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(2, 2, &A);
  c_create_matrix(3, 3, &B);

  int status = c_mult_matrix(&A, &B, &R);
  ck_assert_int_eq(status, CALC_ERROR);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_identity_matrix) {
  c_matrix A = {0}, I = {0}, R = {0};

  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &I);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  I.matrix[0][0] = 1;
  I.matrix[0][1] = 0;
  I.matrix[1][0] = 0;
  I.matrix[1][1] = 1;

  int status = c_mult_matrix(&A, &I, &R);
  ck_assert_int_eq(status, OK);

  matrices_almost_equal(&R, &A);

  c_remove_matrix(&A);
  c_remove_matrix(&I);
  c_remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_null_pointers) {
  c_matrix A = {0}, B = {0}, R = {0};

  c_create_matrix(2, 2, &A);
  c_create_matrix(2, 2, &B);

  ck_assert_int_eq(c_mult_matrix(NULL, &B, &R), ERROR);
  ck_assert_int_eq(c_mult_matrix(&A, NULL, &R), ERROR);
  ck_assert_int_eq(c_mult_matrix(&A, &B, NULL), ERROR);

  c_remove_matrix(&A);
  c_remove_matrix(&B);
}
END_TEST

Suite *test_arithmetic_suite(void) {
  Suite *s;
  TCase *tc_sum, *tc_sub, *tc_mult_num, *tc_mult_mat;

  s = suite_create("Arithmetic");

  tc_sum = tcase_create("Sum");
  tcase_add_test(tc_sum, test_sum_normal_2x2);
  tcase_add_test(tc_sum, test_sum_normal_3x3);
  tcase_add_test(tc_sum, test_sum_invalid_sizes);
  tcase_add_test(tc_sum, test_sum_null_pointer);
  tcase_add_test(tc_sum, test_sum_fractional_numbers);
  suite_add_tcase(s, tc_sum);

  tc_sub = tcase_create("Sub");
  tcase_add_test(tc_sub, test_sub_normal_2x2);
  tcase_add_test(tc_sub, test_sub_result_negative);
  tcase_add_test(tc_sub, test_sub_invalid_sizes);
  tcase_add_test(tc_sub, test_sub_null_matrix);
  suite_add_tcase(s, tc_sub);

  tc_mult_num = tcase_create("Mult Number");
  tcase_add_test(tc_mult_num, test_mult_number_positive);
  tcase_add_test(tc_mult_num, test_mult_number_negative);
  tcase_add_test(tc_mult_num, test_mult_number_zero);
  tcase_add_test(tc_mult_num, test_mult_number_fractional);
  tcase_add_test(tc_mult_num, test_mult_number_null);
  suite_add_tcase(s, tc_mult_num);

  tc_mult_mat = tcase_create("Mult Matrix");
  tcase_add_test(tc_mult_mat, test_mult_normal_2x3_3x2);
  tcase_add_test(tc_mult_mat, test_mult_incompatible_sizes);
  tcase_add_test(tc_mult_mat, test_mult_identity_matrix);
  tcase_add_test(tc_mult_mat, test_mult_null_pointers);
  suite_add_tcase(s, tc_mult_mat);

  return s;
}
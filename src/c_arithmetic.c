#include "c_helpers.h"
#include "c_matrix.h"

static int add_matrices(c_matrix *A, c_matrix *B, c_matrix *result,
                        int sign);
static void fill_add_result(c_matrix *A, c_matrix *B, c_matrix *result,
                            int sign);
static void multiply_elementwise(c_matrix *A, double number,
                                 c_matrix *result);
static int multiply_matrices(c_matrix *A, c_matrix *B, c_matrix *result);

int c_sum_matrix(c_matrix *A, c_matrix *B, c_matrix *result) {
  return add_matrices(A, B, result, 1);
}

int c_sub_matrix(c_matrix *A, c_matrix *B, c_matrix *result) {
  return add_matrices(A, B, result, -1);
}

int c_mult_number(c_matrix *A, double number, c_matrix *result) {
  int status = ERROR;

  if (is_valid_matrix(A) && is_valid_matrix_ptr(result)) {
    status = c_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      multiply_elementwise(A, number, result);
    }
  }

  return status;
}

int c_mult_matrix(c_matrix *A, c_matrix *B, c_matrix *result) {
  int status = ERROR;

  if (is_valid_matrix(A) && is_valid_matrix(B) && is_valid_matrix_ptr(result)) {
    if (A->columns == B->rows) {
      status = c_create_matrix(A->rows, B->columns, result);

      if (status == OK) {
        status = multiply_matrices(A, B, result);
      }
    } else {
      status = CALC_ERROR;
    }
  }

  return status;
}

static void fill_add_result(c_matrix *A, c_matrix *B, c_matrix *result,
                            int sign) {
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + sign * B->matrix[i][j];
    }
  }
}

static int add_matrices(c_matrix *A, c_matrix *B, c_matrix *result,
                        int sign) {
  int status = ERROR;

  if (is_valid_matrix(A) && is_valid_matrix(B) && is_valid_matrix_ptr(result)) {
    if (is_same_size(A, B)) {
      status = c_create_matrix(A->rows, A->columns, result);

      if (status == OK) {
        fill_add_result(A, B, result, sign);
      }
    } else {
      status = CALC_ERROR;
    }
  }

  return status;
}

static void multiply_elementwise(c_matrix *A, double number,
                                 c_matrix *result) {
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
}

static int multiply_matrices(c_matrix *A, c_matrix *B, c_matrix *result) {
  int status = OK;

  for (int i = 0; i < A->rows && status == OK; i++) {
    for (int j = 0; j < B->columns && status == OK; j++) {
      double sum = 0.0;

      for (int k = 0; k < A->columns; k++) {
        sum += A->matrix[i][k] * B->matrix[k][j];
      }

      result->matrix[i][j] = sum;
    }
  }

  return status;
}
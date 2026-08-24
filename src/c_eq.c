#include "c_matrix.h"

static int is_matrices_comparable(const c_matrix *A, const c_matrix *B);
static int compare_elements(const c_matrix *A, const c_matrix *B);

#define EPSILON_FUDGE 0.95

static int doubles_equal(double a, double b) {
  int result;
  double diff = fabs(a - b);
  result = (diff < EPSILON * EPSILON_FUDGE) ? 1 : 0;
  return result;
}

int c_eq_matrix(const c_matrix *A, const c_matrix *B) {
  int result = FAILURE;

  if (is_matrices_comparable(A, B)) {
    result = compare_elements(A, B);
  }

  return result;
}

static int is_matrices_comparable(const c_matrix *A, const c_matrix *B) {
  int ok;

  ok = (A != NULL && B != NULL && A->matrix != NULL && B->matrix != NULL &&
        A->rows == B->rows && A->columns == B->columns);

  return ok;
}

static int compare_elements(const c_matrix *A, const c_matrix *B) {
  int equal = SUCCESS;

  for (int i = 0; i < A->rows && equal == SUCCESS; i++) {
    for (int j = 0; j < A->columns && equal == SUCCESS; j++) {
      if (!doubles_equal(A->matrix[i][j], B->matrix[i][j])) {
        equal = FAILURE;
      }
    }
  }

  return equal;
}
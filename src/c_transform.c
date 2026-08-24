#include "c_helpers.h"
#include "c_matrix.h"

static int is_valid_for_transform(const c_matrix *A,
                                  const c_matrix *result) {
  return is_valid_matrix((c_matrix *)A) && result != NULL;
}

static void fill_transposed_matrix(const c_matrix *A, c_matrix *result) {
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }
}

int c_transpose(const c_matrix *A, c_matrix *result) {
  int status = ERROR;

  if (is_valid_for_transform(A, result)) {
    status = c_create_matrix(A->columns, A->rows, result);

    if (status == OK) {
      fill_transposed_matrix(A, result);
    }
  }

  return status;
}
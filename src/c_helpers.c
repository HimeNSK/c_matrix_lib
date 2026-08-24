#include "c_helpers.h"

#include "c_matrix.h"

int is_valid_size(int rows, int columns) { return (rows > 0 && columns > 0); }

int is_valid_matrix_ptr(const c_matrix *mat) { return mat != NULL; }

double **allocate_row_pointers(int rows) {
  double **matrix = NULL;
  matrix = calloc(rows, sizeof(double *));
  return matrix;
}

int allocate_row_data(double **matrix, int rows, int columns) {
  int status = OK;
  int i = 0;

  for (i = 0; i < rows && status == OK; i++) {
    matrix[i] = calloc(columns, sizeof(double));
    if (matrix[i] == NULL) status = ERROR;
  }

  if (status == ERROR) {
    for (int j = 0; j < i; j++) {
      free(matrix[j]);
      matrix[j] = NULL;
    }
  }

  return status;
}

void free_matrix_data(c_matrix *mat) {
  if (mat != NULL && mat->matrix != NULL) {
    for (int i = 0; i < mat->rows; i++) {
      if (mat->matrix[i] != NULL) {
        free(mat->matrix[i]);
        mat->matrix[i] = NULL;
      }
    }
    free(mat->matrix);
    mat->matrix = NULL;
  }
}

int is_valid_matrix(const c_matrix *mat) {
  return (mat != NULL && mat->matrix != NULL && mat->rows > 0 &&
          mat->columns > 0);
}

int is_same_size(const c_matrix *A, const c_matrix *B) {
  return (is_valid_matrix(A) && is_valid_matrix(B) && A->rows == B->rows &&
          A->columns == B->columns);
}

int is_square_min(const c_matrix *A, int min_size) {
  return (A != NULL && A->matrix != NULL && A->rows >= min_size &&
          A->rows == A->columns);
}
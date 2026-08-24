#include "c_helpers.h"
#include "c_matrix.h"

int c_create_matrix(int rows, int columns, c_matrix *result) {
  int status = ERROR;

  if (is_valid_matrix_ptr(result) && is_valid_size(rows, columns)) {
    result->matrix = allocate_row_pointers(rows);

    if (result->matrix != NULL) {
      status = allocate_row_data(result->matrix, rows, columns);

      if (status == OK) {
        result->rows = rows;
        result->columns = columns;
      } else {
        free(result->matrix);
        result->matrix = NULL;
      }
    }
  }

  return status;
}

void c_remove_matrix(c_matrix *A) {
  if (A != NULL) {
    free_matrix_data(A);
    A->rows = 0;
    A->columns = 0;
  }
}
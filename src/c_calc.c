#include "c_helpers.h"
#include "c_matrix.h"

static double determinant_1x1(const c_matrix *A);
static double determinant_2x2(const c_matrix *A);
static void fill_minor_data(const c_matrix *A, int excluded_row,
                            int excluded_col, c_matrix *minor);
static int get_minor_matrix(const c_matrix *A, int row, int col,
                            c_matrix *minor);
static int compute_determinant_internal(const c_matrix *A, double *result);
static int calculate_determinant_recursive(const c_matrix *A, double *result);
static int calculate_single_complement(const c_matrix *A, int row, int col,
                                       double *value);
static int fill_complements_matrix(const c_matrix *A, c_matrix *result);
static int compute_inverse_formula(const c_matrix *A, c_matrix *result,
                                   double determinant);

static double determinant_1x1(const c_matrix *A) { return A->matrix[0][0]; }

static double determinant_2x2(const c_matrix *A) {
  return (A->matrix[0][0] * A->matrix[1][1]) -
         (A->matrix[0][1] * A->matrix[1][0]);
}

static void copy_minor_element(const c_matrix *A, int i, int j,
                               int excluded_row, int excluded_col,
                               c_matrix *minor, int *minor_i, int *minor_j) {
  if (i != excluded_row && j != excluded_col) {
    minor->matrix[*minor_i][*minor_j] = A->matrix[i][j];
    (*minor_j)++;

    if (*minor_j == minor->columns) {
      *minor_j = 0;
      (*minor_i)++;
    }
  }
}

static void fill_minor_data(const c_matrix *A, int excluded_row,
                            int excluded_col, c_matrix *minor) {
  int minor_i = 0;
  int minor_j = 0;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      copy_minor_element(A, i, j, excluded_row, excluded_col, minor, &minor_i,
                         &minor_j);
    }
  }
}

static int get_minor_matrix(const c_matrix *A, int row, int col,
                            c_matrix *minor) {
  int status = ERROR;
  int minor_rows = A->rows - 1;
  int minor_cols = A->columns - 1;

  if (minor_rows > 0 && minor_cols > 0) {
    status = c_create_matrix(minor_rows, minor_cols, minor);

    if (status == OK) {
      fill_minor_data(A, row, col, minor);
    }
  }

  return status;
}

static int compute_determinant_internal(const c_matrix *A, double *result) {
  int status = OK;

  if (A->rows == 1) {
    *result = determinant_1x1(A);
  } else if (A->rows == 2) {
    *result = determinant_2x2(A);
  } else {
    status = calculate_determinant_recursive(A, result);
  }

  return status;
}

static int calculate_determinant_recursive(const c_matrix *A,
                                           double *result) {
  int status = OK;
  double det = 0.0;

  for (int j = 0; j < A->columns && status == OK; j++) {
    c_matrix minor = {0};
    status = get_minor_matrix(A, 0, j, &minor);

    if (status == OK) {
      double minor_det = 0.0;
      status = compute_determinant_internal(&minor, &minor_det);

      if (status == OK) {
        double sign = ((j % 2) == 0) ? 1.0 : -1.0;
        det += sign * A->matrix[0][j] * minor_det;
      }

      c_remove_matrix(&minor);
    }
  }

  if (status == OK) {
    *result = det;
  }

  return status;
}

static int calculate_single_complement(const c_matrix *A, int row, int col,
                                       double *value) {
  int status = ERROR;
  c_matrix minor = {0};

  status = get_minor_matrix(A, row, col, &minor);

  if (status == OK) {
    double minor_det = 0.0;
    status = c_determinant(&minor, &minor_det);

    if (status == OK) {
      double sign = (((row + col) % 2) == 0) ? 1.0 : -1.0;
      *value = sign * minor_det;
    }

    c_remove_matrix(&minor);
  }

  return status;
}

static int fill_complements_matrix(const c_matrix *A, c_matrix *result) {
  int status = OK;

  for (int i = 0; i < A->rows && status == OK; i++) {
    for (int j = 0; j < A->columns && status == OK; j++) {
      double complement_value = 0.0;
      status = calculate_single_complement(A, i, j, &complement_value);

      if (status == OK) {
        result->matrix[i][j] = complement_value;
      }
    }
  }

  return status;
}

static int compute_inverse_formula(const c_matrix *A, c_matrix *result,
                                   double determinant) {
  int status = ERROR;
  c_matrix complements = {0};
  c_matrix transposed = {0};

  status = c_calc_complements((c_matrix *)A, &complements);

  if (status == OK) {
    status = c_transpose(&complements, &transposed);

    if (status == OK) {
      double factor = 1.0 / determinant;
      status = c_mult_number(&transposed, factor, result);

      if (status != OK) {
        c_remove_matrix(result);
      }
    }
  }

  if (complements.matrix != NULL) {
    c_remove_matrix(&complements);
  }

  if (transposed.matrix != NULL) {
    c_remove_matrix(&transposed);
  }

  return status;
}

int c_determinant(const c_matrix *A, double *result) {
  int status = ERROR;

  if (is_square_min(A, 1) && result != NULL) {
    status = compute_determinant_internal(A, result);
  } else if (A != NULL && result != NULL) {
    status = CALC_ERROR;
  }

  return status;
}

int c_calc_complements(const c_matrix *A, c_matrix *result) {
  int status = ERROR;

  if (is_square_min(A, 2) && result != NULL) {
    status = c_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      status = fill_complements_matrix(A, result);
    }
  } else if (A != NULL && result != NULL) {
    status = CALC_ERROR;
  }

  return status;
}

int c_inverse_matrix(const c_matrix *A, c_matrix *result) {
  int status = ERROR;

  if (is_square_min(A, 2) && result != NULL) {
    double det_value = 0.0;
    status = c_determinant(A, &det_value);

    if (status == OK) {
      if (fabs(det_value) > EPSILON) {
        status = compute_inverse_formula(A, result, det_value);
      } else {
        status = CALC_ERROR;
      }
    }
  } else if (A != NULL && result != NULL) {
    status = CALC_ERROR;
  }

  return status;
}
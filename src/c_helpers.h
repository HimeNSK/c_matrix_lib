#ifndef c_HELPERS_H
#define c_HELPERS_H

#include "c_matrix.h"

int is_valid_size(int rows, int columns);
int is_valid_matrix_ptr(const c_matrix *mat);
int is_valid_matrix(const c_matrix *mat);
int is_same_size(const c_matrix *A, const c_matrix *B);
int is_square_min(const c_matrix *A, int min_size);

double **allocate_row_pointers(int rows);
int allocate_row_data(double **matrix, int rows, int columns);
void free_matrix_data(c_matrix *mat);

#endif

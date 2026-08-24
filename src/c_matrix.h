#ifndef c_MATRIX_H
#define c_MATRIX_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define OK 0
#define ERROR 1
#define CALC_ERROR 2
#define SUCCESS 1
#define FAILURE 0
#define EPSILON 1e-6

typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} c_matrix;

int c_create_matrix(int rows, int columns, c_matrix *result);
void c_remove_matrix(c_matrix *A);
int c_eq_matrix(const c_matrix *A, const c_matrix *B);
int c_sum_matrix(c_matrix *A, c_matrix *B, c_matrix *result);
int c_sub_matrix(c_matrix *A, c_matrix *B, c_matrix *result);
int c_mult_number(c_matrix *A, double number, c_matrix *result);
int c_mult_matrix(c_matrix *A, c_matrix *B, c_matrix *result);
int c_transpose(const c_matrix *A, c_matrix *result);
int c_calc_complements(const c_matrix *A, c_matrix *result);
int c_determinant(const c_matrix *A, double *result);
int c_inverse_matrix(const c_matrix *A, c_matrix *result);

#endif
#ifndef MATRIX_H
#define MATRIX_H

#include <stdbool.h>

#include <cml/vector.h>

typedef struct {
    size_t m;
    size_t n;
    double** data;
} Matrix;

//lifetime funcs
Matrix create_mat(size_t rows, size_t cols, const double data[rows][cols]);
Matrix deep_copy_mat(const Matrix* mat);
void free_mat(Matrix* mat);

//basic scalar operations with matrices
Matrix mat_scalar_sum(Matrix* mat, double scalar, bool deep);
Matrix mat_scalar_mul(Matrix* mat, double scalar, bool deep);

//basic operations between matrices
Matrix mat_sum(const Matrix* mat1, const Matrix* mat2);
Matrix mat_mul(const Matrix* left_mat, const Matrix* right_mat);

//basic operations between matrices and vectors
Vector mat_vec_mul(const Matrix* mat, const Vector* vec);

//matrix transformations
Matrix transpose(const Matrix* mat);

#endif

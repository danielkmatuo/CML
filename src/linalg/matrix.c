#include "cml/vector.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cml/matrix.h>

//OLD IMPLEMENTATION
//static double get_matrix_elem(const Matrix* mat, size_t row, size_t col) {
//    return mat->data[row * mat->n + col];
//}

//static size_t get_matrix_pos(const Matrix* mat, size_t row, size_t col) {
//    return row * mat->n + col;
//}

static Matrix init_mat(size_t rows, size_t cols) {
    double** data = calloc(rows, sizeof(*data));
    for (size_t i = 0; i < rows; i++) {
        data[i] = calloc(cols, sizeof(**data));
    }

    Matrix mat;
    mat.m = rows;
    mat.n = cols;
    mat.data = data;

    return mat;
}

Matrix create_mat(size_t rows, size_t cols, const double data[rows][cols]) {
    Matrix mat = init_mat(rows, cols); 
    for (size_t j = 0; j < cols; j++) {
        for (size_t i = 0; i < rows; i++) {
            mat.data[i][j] = data[i][j];
        }
    } 
    
    return mat;
}

Matrix deep_copy_mat(const Matrix* mat) {
    assert(mat != NULL && mat->data != NULL);

    Matrix copy = init_mat(mat->m, mat->n);

    for (size_t j = 0; j < mat->n; j++) {
        for (size_t i = 0; i < mat->m; i++) {
            copy.data[i][j] = mat->data[i][j];
        }
    }

    return copy;
}

void free_mat(Matrix* mat) {
    if (mat == NULL) {
        printf("Trying to deallocate a NULL Matrix pointer\n");
        return;
    }

    assert(mat->data != NULL);
    
    for (size_t i = 0; i < mat->m; i++) {
        free(mat->data[i]);
    }
    free(mat->data);

    mat->data = NULL;
    mat->m = 0;
    mat->n = 0;

    return;
}

Matrix mat_scalar_sum(Matrix* mat, double scalar, bool deep) {
    assert(mat->data != NULL); 

    if (!deep) {
        Matrix new_mat = init_mat(mat->m, mat->n);

        for (size_t j = 0; j < new_mat.n; j++) {
            for (size_t i = 0; i < new_mat.m; i++) {
                new_mat.data[i][j] = mat->data[i][j] + scalar;               
            }
        }

        return new_mat;
    }

    for (size_t y = 0; y < mat->n; y++) {
        for (size_t x = 0; x < mat->m; x++) {
            mat->data[x][y] = mat->data[x][y] + scalar;
        }
    }

    return *mat;
}

Matrix mat_scalar_mul(Matrix* mat, double scalar, bool deep) {
    assert(mat->data != NULL); 

    if (!deep) {
        Matrix new_mat = init_mat(mat->m, mat->n);

        for (size_t j = 0; j < new_mat.n; j++) {
            for (size_t i = 0; i < new_mat.m; i++) {
                new_mat.data[i][j] = mat->data[i][j] * scalar;               
            }
        }

        return new_mat;
    }

    for (size_t y = 0; y < mat->n; y++) {
        for (size_t x = 0; x < mat->m; x++) {
            mat->data[x][y] = mat->data[x][y] * scalar;
        }
    }

    return *mat;
}

Matrix mat_sum(const Matrix* mat1, const Matrix* mat2) {
    assert(mat1->m == mat2->m && mat1->n == mat2->n);
    assert(mat1->data != NULL && mat2->data != NULL);

    Matrix new_mat = init_mat(mat1->m, mat1->n);

    for (size_t j = 0; j < mat1->n; j++) {
        for (size_t i = 0; i < mat1->m; i++) {
            new_mat.data[i][j] = mat1->data[i][j] + mat2->data[i][j];
        }
    }

    return new_mat;
}

Matrix mat_mul(const Matrix* left_mat, const Matrix* right_mat) {
    assert(left_mat->n == right_mat->m);
    assert(left_mat->data != NULL && right_mat->data != NULL);

    Matrix new_mat = init_mat(left_mat->m, right_mat->n);
    
    for (size_t j = 0; j < new_mat.n; j++) {
        for (size_t i = 0; i < new_mat.m; i++) {
            for (size_t k = 0; k < left_mat->n; k++) {
                new_mat.data[i][j] += left_mat->data[i][k] * right_mat->data[k][j];
            }
        }
    }

    return new_mat;
}

Vector mat_vec_mul(const Matrix* mat, const Vector* vec) {
    assert(mat->n == vec->shape);
    assert(mat->data != NULL && vec->data != NULL);

    double* all_zeros = calloc(mat->m, sizeof(*all_zeros));
    Vector new_vec = create_vec(mat->m, all_zeros); 

    for (size_t i = 0; i < mat->m; i++) {
        for (size_t j = 0; j < vec->shape; j++) {
            new_vec.data[i] += mat->data[i][j] * vec->data[j];
        }
    }

    free(all_zeros);
    return new_vec;
}

Matrix transpose(const Matrix* mat) {
    Matrix mat_t = init_mat(mat->n, mat->m);

    for (size_t j = 0; j < mat->n; j++) {
        for (size_t i = 0; i < mat->m; i++) {
            for (size_t k = 0; k < mat->m; k++) {
                mat_t.data[j][k] = mat->data[k][j];
            }
        }
    }

    return mat_t;
}

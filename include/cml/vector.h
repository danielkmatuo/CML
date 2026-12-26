#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
    size_t shape;
    double* data;
} Vector;

//funcs for managing the lifetime of vectors
Vector create_vec(size_t len, const double* data);
Vector deep_copy_vec(const Vector* vec);
void free_vec(Vector* vec);

//funcs for basic operations between vectors and scalars
Vector vec_scalar_sum(Vector* vec, double scalar, bool deep);
Vector vec_scalar_mul(Vector* vec, double scalar, bool deep);

//funcs for math operations with vecs
Vector vec_sum(const Vector* vec1, const Vector* vec2);
double vec_sqrd_norm(const Vector* vec);
double vec_norm(const Vector* vec);
double dot_product(const Vector* vec1, const Vector* vec2);
double cosine_dot_product(double product, double norm_vec1, double norm_vec2);

//funcs for orthogonality
Vector projection(const Vector* vec, const Vector* direction);
bool are_orthogonal(const Vector* vec1, const Vector* vec2);
Vector normalize_vec(const Vector* vec, double norm);

#endif

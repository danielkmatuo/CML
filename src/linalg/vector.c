#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <cml/vector.h>

static Vector init_vec(int len) {
    double* data = calloc(len, sizeof(double));
    Vector vec = {
        len,
        data
    };

    return vec;
}

Vector create_vec(int len, const double* data) {
    Vector vec = init_vec(len);
    *vec.data = *data;

    return vec;
}

void free_vec(Vector* vec) {
    assert(vec->data != NULL);

    free(vec->data);
    free(vec);
    return;
}

Vector vec_scalar_sum(Vector* vec, double scalar, bool inplace) {
    assert(vec->data != NULL);

    for (int i = 0; i < vec->shape; i++) {
        vec->data[i] = vec->data[i] + scalar;
    }
    
    if (!inplace) {
        Vector new_vec = *vec;
        return new_vec;
    }

    return *vec;
}

Vector vec_scalar_mul(Vector* vec, double scalar, bool inplace) {
    assert(vec->data != NULL);

    for (int i = 0; i < vec->shape; i++) {
        vec->data[i] = vec->data[i] * scalar;
    }

    if (!inplace) {
        Vector new_vec = *vec;
        return new_vec;
    }

    return *vec;
}

Vector vec_sum(const Vector* vec1, const Vector* vec2) {
    assert(vec1->shape == vec2->shape && vec1->data != NULL && vec2->data != NULL); 

    Vector new_vec = init_vec(vec1->shape);

    for (int i = 0; i < vec1->shape; i++) {
        new_vec.data[i] = vec1->data[i] + vec2->data[i]; 
    } 

    return new_vec;
}

double vec_norm(const Vector* vec) {
    assert(vec->data != NULL);

    double norm = 0.0;    
    for (int i = 0; i < vec->shape; i++) {
        norm = norm + (vec->data[i] * vec->data[i]);
    }

    return norm;
}

double dot_product(const Vector* vec1, const Vector* vec2) {
    assert(vec1->shape == vec2->shape && vec1->data != NULL && vec2->data != NULL);

    double product = 0.0;
    for (int i = 0; i < vec1->shape; i++) {
        product += product + (vec1->data[i] * vec2->data[i]); 
    }

    return product;
}

double cosine_dot_product(double product, double norm_vec1, double norm_vec2) {
    double scalar = product / (norm_vec1 * norm_vec2);
    double result = cos(scalar);

    return result;
}


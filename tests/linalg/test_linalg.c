#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "cml/matrix.h"
#include "cml/vector.h"
#include <cml/linalg.h>

int main() { 
    //Vector creation    
    double vec1_data[] = {1, 2, 3, 4};
    double vec2_data[] = {1, 1, 1, 1};

    size_t vec_shape = 4;
    
    Vector vec1 = create_vec(vec_shape, vec1_data);
    Vector vec2 = create_vec(vec_shape, vec2_data);

    //Vector operations with scalars
    Vector vec3 = vec_scalar_sum(&vec1, 1.0, true);
    assert(vec1.data == vec3.data);

    Vector vec4 = vec_scalar_mul(&vec2, 2.0, false);
    assert(vec2.data != vec4.data);

    printf("Vector 2:\n");
    for (size_t i = 0; i < vec_shape; i++) {
        printf("%f\n", vec2.data[i]);
    }

    printf("Vector 4:\n");
    for (size_t i = 0; i < vec_shape; i++) {
        printf("%f\n", vec4.data[i]);
    }

    //dot product
    double result = dot_product(&vec2, &vec4);
    printf("Dot product vec2 x vec4: %f\n", result);
    assert(result == 8.0);

    //norm
    double x_data[] = {1.0, 0.0};
    double y_data[] = {0.0, 1.0};
    Vector x = create_vec(2, x_data);
    Vector y = create_vec(2, y_data);

    double sqrd_norm = vec_sqrd_norm(&x);
    double x_norm = vec_norm(&x);

    assert(sqrd_norm == 1.0);
    assert(x_norm == 1.0);

    //cosine similarity
    double xy = dot_product(&x, &y);
    double y_norm = vec_norm(&y); 
    double cos_sim = cosine_dot_product(xy, x_norm, y_norm);

    assert(cos_sim == 0.0);

    free_vec(&vec1);
    free_vec(&vec2);
    free_vec(&vec4);
    free_vec(&x);
    free_vec(&y);

    double identity_data[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
    double left_data[3][3] = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
    double right_data[3][2] = {{1, 1}, {1, 1}, {1, 1}};
    
    size_t m = 3;
    size_t n = 2;

    Matrix identity = create_mat(m, m, identity_data);
    Matrix left = create_mat(m, m, left_data);
    Matrix right = create_mat(m, n, right_data);

    assert(identity.m == m && identity.n == m && left.m == m && left.n == m && right.n == n);
    assert(identity.data[0][0] == 1.0 && identity.data[1][1] == 1.0 && identity.data[2][2] == 1.0);

    free_mat(&identity);
    free_mat(&left);
    free_mat(&right);
}



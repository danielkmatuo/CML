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
    printf("Vector 1 data equal to Vector 3 data: %d\n", vec1.data == vec3.data);

    Vector vec4 = vec_scalar_mul(&vec2, 2.0, false);
    printf("Vector 2 data equal to Vector 4 data: %d\n", vec2.data == vec4.data);

    //dot product
    double result = dot_product(&vec2, &vec4);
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
}



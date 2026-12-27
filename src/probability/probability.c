#include <assert.h>
#include <math.h>
#include <stdio.h>

#include <cml/linalg.h>
#include <cml/probability.h>

double expected_value(const Vector* probs, const Vector* vars) {
    assert(probs->data != NULL && vars->data != NULL);
    assert(probs->shape == vars->shape);
    size_t len = probs->shape;
    double expected = 0.0;

    for (size_t i = 0; i < len; i++) {
        expected += probs->data[i] * vars->data[i]; 
    }

    return expected;
}

double simple_mean(const Vector* feature) {
    assert(feature->data != NULL);

    size_t len = feature->shape;
    double nominator = 0.0;

    for (size_t i = 0; i < len; i++) {
        nominator += feature->data[i];
    }
    
    return nominator / len;
}

double variance(const Vector* feature) {
    assert(feature != NULL);

    double mean = simple_mean(feature);  
    size_t len = feature->shape;
    double nominator = 0.0;

    for (size_t i = 0; i < len; i++) {
        nominator += pow(feature->data[i] - mean, 2); 
    }

    return nominator / (len - 1);
}

double covariance(const Vector* feature1, const Vector* feature2) {
    assert(feature1->data != NULL && feature2->data != NULL);
    assert(feature1->shape == feature2->shape);

    double mean_x = simple_mean(feature1);
    double mean_y = simple_mean(feature2);
    size_t len = feature1->shape;
    double nominator = 0.0;

    for (size_t i = 0; i < len; i++) {
        nominator += (feature1->data[i] - mean_x) * (feature2->data[i] - mean_y);
    }

    return nominator / (len - 1);
}

double pearson_correlation(const Vector* feature1, const Vector* feature2) {
    assert(feature1->data != NULL && feature2->data != NULL);
    assert(feature1->shape == feature2->shape);

    double mean_x = simple_mean(feature1);
    double mean_y = simple_mean(feature2);
    double nominator = 0.0;
    double denominator = 0.0;

    for (size_t i = 0; i < feature1->shape; i++) {
        nominator += (feature1->data[i] - mean_x) * (feature2->data[i] - mean_y);
        denominator += sqrt(pow(feature1->data[i] - mean_x, 2) * pow(feature2->data[i] - mean_y, 2));
    }
    
    assert(denominator != 0.0);

    return nominator / denominator;
}

Vector center_data(const Vector* feature) {
    assert(feature->data != NULL);

    double mean = simple_mean(feature);
    Vector new_vec = deep_copy_vec(feature);

    for (size_t i = 0; i < feature->shape; i++) {
        new_vec.data[i] -= mean; 
    }

    return new_vec;
}

#include <assert.h>
#include <stddef.h>

#include "cml/vector.h"
#include <cml/probability.h>

int main() {
    double feature_data[] = {1.0, 2.0, 3.0, 4.0, 5.0};    
    size_t shape = 5;

    Vector feature = create_vec(shape, feature_data);

    double feat_mean = simple_mean(&feature);
    assert(feat_mean == 3.0);

    Vector centered_feat = center_data(&feature);

    double sum = 0.0;
    for (size_t i = 0; i < centered_feat.shape; i++) {
        sum += centered_feat.data[i]; 
    }
    assert(sum == 0.0);

    double feat_var = variance(&feature);
    assert(feat_var == 2.5);
    
    Vector feature2 = deep_copy_vec(&feature);
    feature2 = vec_scalar_mul(&feature2, 2.0, true);

    double cov_xx = covariance(&feature, &feature);
    double cov_xy = covariance(&feature, &feature2);

    assert(cov_xx == feat_var);
    assert(cov_xy == 5.0);

    double corr_xy = pearson_correlation(&feature, &feature2);

    assert(corr_xy == 1.0);

    free_vec(&feature);
    free_vec(&feature2);
    free_vec(&centered_feat);
}

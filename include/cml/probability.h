#ifndef PROBABILITY_H
#define PROBABILITY_H

#include "cml/vector.h"
#include "cml/matrix.h"

//funcs for the main metrics
double expected_value(const Vector* probs, const Vector* vars);
double simple_mean(const Vector* feature);
double variance(const Vector* feature);
double covariance(const Vector* feature1, const Vector* feature2);
double pearson_correlation(const Vector* feature1, const Vector* feature2);

//funcs for transformations
Vector center_data(const Vector* feature);

#endif

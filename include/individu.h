#ifndef INDIVIDU_H
#define INDIVIDU_H

#include "types.h"

Individual individual_init_iterative(size_t length);
Individual individual_init_recursive(size_t length);
int individual_decode(Individual individual);
void individual_crossover(Individual individual1, Individual individual2,
                          float p_cross);
float compute_quality(Individual individual, const QualityConfig *config);

#endif

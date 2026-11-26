#ifndef POPULATION_H
#define POPULATION_H

#include "types.h"

Population population_init_random(size_t size, size_t length);
PopulationCell *quicksort_partition(PopulationCell *i, PopulationCell *j,
                                    PopulationCell *pivot,
                                    PopulationCell *previous_i,
                                    const QualityConfig *config);
void quicksort(PopulationCell *begin, PopulationCell *end,
               PopulationCell *previous_begin, const QualityConfig *config);
Population population_select_best(Population population, size_t t_select);
Population population_crossover(Population p1, size_t population_size,
                                float p_cross);

#endif

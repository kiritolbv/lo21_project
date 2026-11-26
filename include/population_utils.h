#ifndef POPULATION_UTILS_H
#define POPULATION_UTILS_H

#include "types.h"

Population population_create(void);
PopulationCell *population_head(Population population);
PopulationCell *population_tail(Population population);
PopulationCell *population_cell_next(PopulationCell *cell);
Individual population_cell_individual(PopulationCell *cell);
Population population_push_front(Population population, Individual individual);
Population population_push_back(Population population, Individual individual);
Individual population_random_individual(Population population);
void population_destroy(Population population);

#endif

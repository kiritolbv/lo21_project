#ifndef INDIVIDUAL_UTILS_H
#define INDIVIDUAL_UTILS_H

#include <stdio.h>

#include "types.h"

Individual individual_create(void);
BitCell *individual_head(Individual individual);
BitCell *individual_tail(Individual individual);
BitCell *bit_cell_next(BitCell *cell);
Bit bit_cell_value(BitCell *cell);
Individual individual_push_front(Individual individual, Bit bit);
Individual individual_push_back(Individual individual, Bit bit);
Individual individual_copy(Individual individual);
void individual_destroy(Individual individual);
void individual_print(Individual individual, FILE *stream);
float quality_f1(float scaled_value);
float quality_f2(float scaled_value);

#endif

#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <stdint.h>

int random_int(int min, int max);
float random_real(float min, float max);
int power(int base, unsigned int exponent);
void swap(void *a, void *b, size_t size);

#endif

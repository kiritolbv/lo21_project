#ifndef TYPES_H
#define TYPES_H

#include <stddef.h>
#include <stdint.h>

typedef unsigned char Bit;

typedef struct BitCell {
    Bit value;
    struct BitCell *next;
} BitCell;

typedef struct {
    BitCell *head;
    size_t length;
} Individual;

typedef struct PopulationCell {
    Individual individual;
    struct PopulationCell *next;
} PopulationCell;

typedef struct {
    PopulationCell *head;
    PopulationCell *tail;
    size_t size;
} Population;

typedef float (*QualityFunction)(float scaled_value);

typedef struct {
    const char *name;
    QualityFunction function;
    float a;
    float b;
    size_t length;
} QualityConfig;

#endif

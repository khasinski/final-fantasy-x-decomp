#ifndef FFX_09475_TRIANGLE_SELECTION_H
#define FFX_09475_TRIANGLE_SELECTION_H
#include "common.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];

typedef struct {
    u16 vertices[3];
    u8 reserved06[0x16];
} Triangle;

typedef struct {
    Matrix *matrix;
    Vec *vertices;
    const Triangle *triangle;
} Hit;

/* Retained by each attached actor, including its mesh transform and original vertices. */
typedef struct {
    Vec rotation, direction;
    Matrix *matrix;
    Vec *points[3];
} Selected;
#endif

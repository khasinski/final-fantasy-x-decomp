#ifndef OVERLAYS_TYPES_PARAM2_H
#define OVERLAYS_TYPES_PARAM2_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    u32 pad[2];
} Param2;

#endif

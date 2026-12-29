#ifndef OVERLAYS_TYPES_PARAM1_H
#define OVERLAYS_TYPES_PARAM1_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *f0;
    union {
        void *f4;
        struct {
            u8 b4;
            u8 b5;
        } b;
    } u;
    u32 pad[2];
} Param1;

#endif

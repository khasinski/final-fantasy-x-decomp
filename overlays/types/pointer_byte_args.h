#ifndef OVERLAYS_TYPES_ARGS2B_H
#define OVERLAYS_TYPES_ARGS2B_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *a;
    u8 pad04;
    u8 b;
} Args2B;

#endif

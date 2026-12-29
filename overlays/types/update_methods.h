#ifndef OVERLAYS_TYPES_METHODS_H
#define OVERLAYS_TYPES_METHODS_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *unused[7];
    void (*update)(Update *);
} Methods;

#endif

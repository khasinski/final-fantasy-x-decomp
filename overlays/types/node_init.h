#ifndef OVERLAYS_TYPES_NODEINIT_H
#define OVERLAYS_TYPES_NODEINIT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *object, *parent, *source;
} NodeInit;

#endif

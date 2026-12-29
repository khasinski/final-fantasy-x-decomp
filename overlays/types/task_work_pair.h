#ifndef OVERLAYS_TYPES_OVLTASK_H
#define OVERLAYS_TYPES_OVLTASK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    int w00;
    void *p04;
} OvlTask;

#endif

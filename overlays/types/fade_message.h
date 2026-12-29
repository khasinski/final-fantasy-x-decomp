#ifndef OVERLAYS_TYPES_FADEMSG_H
#define OVERLAYS_TYPES_FADEMSG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *fade;
    void *parent;
    float rate;
    float end;
} FadeMsg;

#endif

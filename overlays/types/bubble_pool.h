#ifndef OVERLAYS_TYPES_PTPOOL_H
#define OVERLAYS_TYPES_PTPOOL_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    int count;
    PtObj *objs;
} PtPool;

#endif

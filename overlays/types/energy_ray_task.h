#ifndef OVERLAYS_TYPES_TASKCTX5008_H
#define OVERLAYS_TYPES_TASKCTX5008_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *task;
    Obj5008 *obj;
} TaskCtx5008;

#endif

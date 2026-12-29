#ifndef OVERLAYS_TYPES_ARGA000_H
#define OVERLAYS_TYPES_ARGA000_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    ObjA000 *obj;
    EgoNode *parent;
    void *p08;
    void *p0C;
} ArgA000;

#endif

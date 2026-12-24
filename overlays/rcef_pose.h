#ifndef FFX_RCEF_POSE_H
#define FFX_RCEF_POSE_H

#include "rcef_overlay.h"

static inline void rcef_obj_set_pos(RcefObj *obj, float x, float y, float z)
{
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->pos[2] = z;
    obj->pos[3] = 0;
}

/* Angles in degrees. */
static inline void rcef_obj_set_rot(RcefObj *obj, float x, float y, float z)
{
    obj->rot[0] = x;
    obj->rot[1] = y;
    obj->rot[2] = z;
    obj->rot[3] = 0;
}

static inline void rcef_obj_set_scale(RcefObj *obj, float scale)
{
    obj->scale[0] = scale;
    obj->scale[1] = scale;
    obj->scale[2] = scale;
    obj->scale[3] = 0.0f;
}

#endif

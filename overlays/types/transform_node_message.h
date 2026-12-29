#ifndef OVERLAYS_TYPES_NODEMSG_H
#define OVERLAYS_TYPES_NODEMSG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct { NodeObj *obj; FlagObj *grp; void *res; VecObj *pos; VecObj *rot; VecObj *scale; } NodeMsg;

#endif

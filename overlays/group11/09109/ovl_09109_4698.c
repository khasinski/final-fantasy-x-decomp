/* 09286 trail draw (1036 B). */

#include "common.h"
#include "vu0.h"
#include "ffx/types.h"

#include "../../animated_trail.h"

#include "ovl_resident.h"
extern ShapeDrawParams g_ovl_draw;
extern void *op_shape_draw(void *, void *);


#define SHARED_FN animated_trail_draw
#include "shared/ovl_09286_51d8_09109.inc.c"
#undef SHARED_FN

/* 09286 trail draw (1036 B). */

#include "common.h"
#include "vu0.h"
#include "ffx/types.h"

#include "animated_trail.h"

#include "shared/battle/resident_api.h"
extern ShapeDrawParams g_ovl_draw;
extern void *op_shape_draw(void *, void *);


#define SHARED_FN animated_trail_draw
#include "animated_shape_trail_draw.inc.c"
#undef SHARED_FN

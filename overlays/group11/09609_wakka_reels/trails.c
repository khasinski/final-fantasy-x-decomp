#include "shared/particle/trail/animated_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "shared/battle/resident_api.h"
extern ShapeDrawParams g_shape_draw_work;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void *op_shape_draw(void *, ShapeDrawParams *);

#define ANIMATED_TRAIL_DRAW animated_trail_draw
#include "families/wakka_overdrive/animated_trail_draw.inc.c"

#include "shared/particle/trail/seeded_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "shared/battle/resident_api.h"
extern ShapeDrawParams g_shape_draw_work;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void *op_shape_draw(void *, ShapeDrawParams *);

#define SEEDED_TRAIL_DRAW seeded_trail_draw_zbias
#define TRAIL_ZBIAS
#include "families/wakka_overdrive/seeded_trail_draw.inc.c"

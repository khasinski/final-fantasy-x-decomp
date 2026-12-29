#include "trail_draw.h"
#include "shared/particle/trail/animated_trail.h"
#include "shape_player.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

#define ANIMATED_TRAIL_DRAW animated_trail_draw_gated
#define TRAIL_PAUSES
#include "families/wakka_overdrive/animated_trail_draw.inc.c"

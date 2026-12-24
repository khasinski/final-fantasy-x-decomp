#include "trail_draw.h"
#include "animated_trail.h"
#include "shape_player_gated.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

#define ANIMATED_TRAIL_DRAW animated_trail_draw_gated
#define TRAIL_PAUSES
#include "../../animated_trail_draw.inc.c"

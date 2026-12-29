#include "trail_draw.h"
#include "shot_scene.h"
#include "shape_player.h"
#include "vu0.h"

#include "resident_api.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SEEDED_TRAIL_DRAW seeded_trail_draw_zbias_gated
#define TRAIL_ZBIAS
#define TRAIL_PAUSES
#include "seeded_trail_draw.inc.c"

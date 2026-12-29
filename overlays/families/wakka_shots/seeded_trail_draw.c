#include "trail_draw.h"
#include "shared/battle/overdrive/shot_scene_resources.h"
#include "shape_player.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SEEDED_TRAIL_DRAW seeded_trail_draw_zbias_gated
#define TRAIL_ZBIAS
#define TRAIL_PAUSES
#include "families/wakka_overdrive/seeded_trail_draw.inc.c"

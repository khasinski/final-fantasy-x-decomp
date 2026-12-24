#include "trail_draw.h"
#include "trail_scene.h"
#include "shape_player_gated.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SEEDED_TRAIL_DRAW seeded_trail_draw_zbias_gated
#define TRAIL_ZBIAS
#define TRAIL_PAUSES
#include "../../seeded_trail_draw.inc.c"

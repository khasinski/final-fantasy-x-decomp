#include "trail_scene.h"

extern s32 D_01B00A60[];
extern float D_01B00A70[];

void reels_status_ball_aura_start(TrailFlight *item, s32 mode) {
    particle_mgr_start(&D_01B0B2D0, &item->moving, D_01B00A60[mode], 0, 0, 0, D_01B00A70[mode]);
}

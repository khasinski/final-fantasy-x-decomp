#include "shared/battle/overdrive/shot_scene_resources.h"

extern s32 g_status_ball_aura_particle_ids[];
extern float g_status_ball_aura_scales[];

void reels_status_ball_aura_start(TrailFlight *item, s32 mode) {
    particle_mgr_start(&g_particle_mgr, &item->moving, g_status_ball_aura_particle_ids[mode], g_status_ball_aura_scales[mode], 0, 0, 0);
}

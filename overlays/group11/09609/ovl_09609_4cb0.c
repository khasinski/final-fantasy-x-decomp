#include "scene.h"

extern s32 g_status_ball_aura_particle_ids[];
extern float g_status_ball_aura_scales[];

void reels_status_ball_aura_start(TrailFlight *arg0, s32 arg1) {
    particle_mgr_start(&g_particle_mgr, &arg0->moving, g_status_ball_aura_particle_ids[arg1], 0, 0, 0, g_status_ball_aura_scales[arg1]);
}

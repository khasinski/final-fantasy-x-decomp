#include "shared/battle/overdrive/reels_scene_work.h"
#include "vu0.h"

void reels_status_aura_start(void) {
    ReelsScene *work = g_scene;
    P8PObj *sub = &work->objects[16];
    float *dst;
    float *src;

    particle_mgr_start(&g_particle_mgr, sub, 0x10, 0.1f, 0, 0, 0);
    dst = sub->trans.f;
    src = work->origin.f;
    MMI_COPY_VEC_A3(dst, src);
    sub->rot.v.y = work->yaw;
}

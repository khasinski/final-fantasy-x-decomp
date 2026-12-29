#include "scene_work.h"
#include "shared/battle/resident_api.h"

extern P8PppMgr g_particle_mgr;
extern Scene9642 *g_scene_work;

extern int particle_mgr_free(void *, void *);

void shiva_summon_short_cloak_drop_start(void)
{
    Scene9642 *work = g_scene_work;
    int i;

    work->poses[2].position.v.y -= 30.0f;
    for (i = 0; i < 3; i++) {
        particle_mgr_free(&g_particle_mgr, &work->objects[4 + i]);
    }
    work->emissionFrames = 0x14;
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}

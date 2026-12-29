#include "shared/three_pass_mesh_state.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09206 *g_scene_work;


void shiva_summon_cloak_drop_start(void)
{
    MeshEffect09206 *s2 = g_scene_work;
    P8PObj *s0 = &s2->objects[4];
    s32 i;

    s2->poses[3].position.v.y -= 30.0f;
    for (i = 0; i < 3; i++) {
        particle_mgr_free(&g_particle_mgr, s0);
        s0++;
    }
    s2->emissionFrames = 0x14;
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}

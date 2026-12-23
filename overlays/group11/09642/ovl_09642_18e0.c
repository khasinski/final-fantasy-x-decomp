#include "scene.h"
#include "ovl_resident.h"

extern P8PppMgr D_01B08FE0;
extern Scene9642 *D_01B09148;

extern void particle_mgr_free(void *, void *);

void shiva_summon_short_cloak_drop_start(void)
{
    Scene9642 *w = D_01B09148;
    int i;

    w->poses[2].position.v.y -= 30.0f;
    for (i = 0; i < 3; i++) {
        particle_mgr_free(&D_01B08FE0, &w->objects[4 + i]);
    }
    w->emissionFrames = 0x14;
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}

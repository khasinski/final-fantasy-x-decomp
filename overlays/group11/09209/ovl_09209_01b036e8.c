#include "scene.h"
#include "vu0.h"

extern u8 g_particle_mgr[];
extern DiamondDustScene *g_scene_work;

extern void particle_mgr_start(void *, void *, int, float, int, int, int);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void diamond_dust_ice_mist_start(void)
{
    P8PObj *it = &g_scene_work->particles[4];
    DiamondDustScene *s = g_scene_work;

    particle_mgr_start(g_particle_mgr, it, 4, 0.12f, 0, 0, 0);
    copy_vec(&s->particles[4].trans.f, s->focusPos);
    it->rot.v.y = s->casterYaw;
    it->offset.v.z = 95.0f;
    it->trans.f[1] -= 1.0f;
}

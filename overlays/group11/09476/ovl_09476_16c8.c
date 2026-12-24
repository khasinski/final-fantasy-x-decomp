#include "vu0.h"
#include "particle_projectile.h"
#include "ovl_resident.h"

extern u8 g_particle_mgr[];

extern void particle_mgr_start(void *, void *, int, int, float, int, int);
extern P8PObj *particle_obj_pool_alloc(void);

void wakizashi_wave_trail_cb(ParticleProjectile *wave)
{
    P8PObj *trail = particle_obj_pool_alloc();

    if (trail != 0) {
        float r = (op_random_p(1.0f) + 0.5f) * 0.02f;
        particle_mgr_start(g_particle_mgr, trail, 4, 0, r, 0, 0);
        MMI_COPY_VEC_A3(&trail->trans, &wave->object.trans);
        trail->trans.v.y -= 1.0f;
        trail->rot.v.y = wave->object.rot.v.y;
    }
}

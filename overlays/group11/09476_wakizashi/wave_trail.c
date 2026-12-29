#include "shared/math/vector_ops.h"
#include "shared/particle/particle_projectile.h"
#include "shared/battle/resident_api.h"

extern u8 g_particle_mgr[];

extern void *particle_mgr_start(void *, void *, int, float, int, int, int);
extern P8PObj *particle_obj_pool_alloc(void);

void wakizashi_wave_trail_cb(ParticleProjectile *wave)
{
    P8PObj *trail = particle_obj_pool_alloc();

    if (trail != 0) {
        float scale = (op_random_p(1.0f) + 0.5f) * 0.02f;
        particle_mgr_start(g_particle_mgr, trail, 4, scale, 0, 0, 0);
        copy_vec(&trail->trans, &wave->object.trans);
        trail->trans.v.y -= 1.0f;
        trail->rot.v.y = wave->object.rot.v.y;
    }
}

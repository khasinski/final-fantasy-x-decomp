/* 09215 particle burst callback (560 B). */

#include "particle_projectile.h"
#include "shape_particle.h"
#include "ovl_resident.h"

extern P8PppMgr g_ovl_mgr;

extern void **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void shape_player_init(void *, void *);
extern ShapeParticle *simple_particle_pool_alloc(void);

void burst_breath_emit_sparks_cb(ParticleProjectile *obj)
{
    int i;

    for (i = 0; i < 6; i++) {
        ShapeParticle *part = simple_particle_pool_alloc();
        if (part == 0) {
            return;
        }
        shape_player_init(part, *particle_mgr_get_shape_anim(&g_ovl_mgr, 0));
        sceVu0CopyVector(&part->position[0], obj->object.trans.f);
        part->velocity[0] = (frnd() - 1.5f) * 0.6f;
        part->velocity[1] = (frnd() - 1.5f) * 0.6f;
        part->velocity[2] = (frnd() - 1.5f) * 0.6f;
        part->angle = 0.0f;
        part->scale = 0.008f;
        part->life = 16;
        part->colorDuration = 16;
        part->endColor.rgba[3] = 0;
    }

    for (i = 0; i < 6; i++) {
        ShapeParticle *part = simple_particle_pool_alloc();
        if (part == 0) {
            return;
        }
        shape_player_init(part, *particle_mgr_get_shape_anim(&g_ovl_mgr, 1));
        sceVu0CopyVector(&part->position[0], obj->object.trans.f);
        part->position[0] += obj->velocity[0] * (frnd() - 1.5f);
        part->position[1] += obj->velocity[1] * (frnd() - 1.5f);
        part->position[2] += obj->velocity[2] * (frnd() - 1.5f);
        part->velocity[0] = (frnd() - 1.5f) * 0.6f;
        part->velocity[1] = (frnd() - 1.5f) * 0.6f;
        part->velocity[2] = (frnd() - 1.5f) * 0.6f;
        part->angle = op_random(3.1415927410125732f);
        part->scale = 0.15f;
        part->life = 16;
        part->colorDuration = 16;
        part->endColor.rgba[3] = 0;
    }
}

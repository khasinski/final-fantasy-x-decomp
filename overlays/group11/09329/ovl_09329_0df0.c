#include "particle_flight.h"
#include "vu0.h"

#include "externs.h"

extern P8PObj g_ground_impact_particles[];

extern void particle_mgr_start(void *, P8PObj *, s32, float, s32, s32, s32);

void shape_projectile_ground_impact_cb(Flight *s2)
{
    if (s2->pos.x > -55.0f && s2->pos.x < 55.0f && s2->pos.z > -91.0f && s2->pos.y >= 0.0f) {
        P8PObj *obj;

        s2->flags |= 2;
        if (s2->vel.y != 0.0f) {
            float t = 1.0f - (-(s2->pos.y - s2->vel.y) / s2->vel.y);
            s2->pos.x -= s2->vel.x * t;
            s2->pos.z -= s2->vel.z * t;
        }
        s2->pos.y = 0.0f;
        MMI_COPY_VEC_A3(&s2->target, &s2->pos);
        obj = &g_ground_impact_particles[s2->index];
        particle_mgr_start(g_particle_mgr, obj, 2, 0.1f, 0, 0, 0);
        MMI_COPY_VEC_A3(&obj->trans, &s2->target);
        s2->cbMove = 0;
        shape_projectile_spawn_bounce_debris(s2);
    }
}

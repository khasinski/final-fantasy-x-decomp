#include "common.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "externs.h"
typedef struct {
    u8 pad00[0xD0];
    Vec4 vecD0;
    u8 padE0[0x50];
} Obj130_09329;

typedef struct {
    u8 pad00[0x10];
    Vec4 pos;
    u8 pad20[0x240];
    Vec4 pos260;
    float vx;
    float vy;
    float vz;
    float vw;
    void *cb280;
    void *cb284;
    u8 pad288[0xC];
    s32 idx294;
    u16 flags298;
    u8 pad29A[0x6];
} Work2A0_09329;

extern Obj130_09329 g_ground_impact_particles[];

extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);

void shape_projectile_ground_impact_cb(Work2A0_09329 *s2)
{
    if (s2->pos.x > -55.0f && s2->pos.x < 55.0f && s2->pos.z > -91.0f && s2->pos.y >= 0.0f) {
        Obj130_09329 *obj;

        s2->flags298 |= 2;
        if (s2->vy != 0.0f) {
            float t = 1.0f - (-(s2->pos.y - s2->vy) / s2->vy);
            s2->pos.x -= s2->vx * t;
            s2->pos.z -= s2->vz * t;
        }
        s2->pos.y = 0.0f;
        MMI_COPY_VEC_A3(&s2->pos260, &s2->pos);
        obj = &g_ground_impact_particles[s2->idx294];
        particle_mgr_start(g_particle_mgr, obj, 2, 0, 0, 0, 0.1f);
        MMI_COPY_VEC_A3(&obj->vecD0, &s2->pos260);
        s2->cb280 = 0;
        shape_projectile_spawn_bounce_debris(s2);
    }
}

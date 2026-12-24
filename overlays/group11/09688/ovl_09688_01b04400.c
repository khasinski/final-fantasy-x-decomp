#include "scene.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
#define COPY_VEC(dst, src) copy_vec((dst), (src))

extern void reels_elem_hit_start_with_se(SceneMotion *a0, float *a1, s32 a2);
extern void sceVu0UnitMatrix(float (*m)[4]);
extern void seeded_trail_draw_zbias(SeededTrail *a0, float (*m)[4], float *v);

void reels_elem_ball_flight_task_underwater(P8Task *a0)
{
    float m00[4][4];
    float v40[4];
    SceneMotion *ent = a0->arg.work;
    TrailGroup *sub = &g_scene->subA;
    SeededTrail *trail = &ent->trail;

    if (ent->remaining > 0) {
        ent->remaining--;
    }

    if (ent->remaining >= 0) {
        float t = (float)ent->remaining / (float)ent->duration;
        float omt = 1.0f - t;
        s32 i;
        for (i = 0; i < 3; i++) {
            v40[i] = ent->end[i] * omt + ent->start[i] * t;
        }
        v40[3] = 1.0f;
        reels_elem_spawn_particles(sub->mode, v40);
        blitz_weapon_draw_mdc_underwater(ent->rotation, v40, 0x80);
        COPY_VEC(ent->object.trans.f, v40);
        if (ent->remaining == 0) {
            s32 mode;
            reels_elem_hit_start_with_se(ent, ent->rotation, sub->mode);
            particle_mgr_free(&g_particle_mgr, &ent->object);
            mode = sub->mode;
            if (mode == 0) {
                ent->remaining--;
            } else {
                sub->completed++;
                effect_task_free(a0);
                return;
            }
        }
    } else {
        if (trail->steps <= 0) {
            sub->completed++;
            effect_task_free(a0);
            return;
        }
        trail->steps--;
        COPY_VEC(v40, ent->end);
    }

    if (sub->mode == 0) {
        sceVu0UnitMatrix(m00);
        m00[2][2] = 0.2f;
        m00[1][1] = 0.2f;
        m00[0][0] = 0.2f;
        seeded_trail_draw_zbias(trail, m00, v40);
    }
}

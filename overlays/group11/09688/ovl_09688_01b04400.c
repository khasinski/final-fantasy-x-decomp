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

void reels_elem_ball_flight_task_underwater(P8Task *task)
{
    float basis[4][4];
    float position[4];
    SceneMotion *ent = task->arg.work;
    TrailGroup *group = &g_scene->elem;
    SeededTrail *trail = &ent->trail;

    if (ent->remaining > 0) {
        ent->remaining--;
    }

    if (ent->remaining >= 0) {
        float t = (float)ent->remaining / (float)ent->duration;
        float omt = 1.0f - t;
        s32 i;
        for (i = 0; i < 3; i++) {
            position[i] = ent->end[i] * omt + ent->start[i] * t;
        }
        position[3] = 1.0f;
        reels_elem_spawn_particles(group->mode, position);
        blitz_weapon_draw_mdc_underwater(ent->rotation, position, 0x80);
        COPY_VEC(ent->object.trans.f, position);
        if (ent->remaining == 0) {
            s32 mode;
            reels_elem_hit_start_with_se(ent, ent->rotation, group->mode);
            particle_mgr_free(&g_particle_mgr, &ent->object);
            mode = group->mode;
            if (mode == 0) {
                ent->remaining--;
            } else {
                group->completed++;
                effect_task_free(task);
                return;
            }
        }
    } else {
        if (trail->steps <= 0) {
            group->completed++;
            effect_task_free(task);
            return;
        }
        trail->steps--;
        COPY_VEC(position, ent->end);
    }

    if (group->mode == 0) {
        sceVu0UnitMatrix(basis);
        basis[2][2] = 0.2f;
        basis[1][1] = 0.2f;
        basis[0][0] = 0.2f;
        seeded_trail_draw_zbias(trail, basis, position);
    }
}

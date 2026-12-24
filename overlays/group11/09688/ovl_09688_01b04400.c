#include "scene.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
#define COPY_VEC(dst, src) copy_vec((dst), (src))

extern void reels_elem_hit_start_with_se(TrailFlight *item, float *rot, s32 kind);
extern void sceVu0UnitMatrix(float (*m)[4]);
extern void seeded_trail_draw_zbias(SeededTrail *trail, float (*m)[4], float *v);

void reels_elem_ball_flight_task_underwater(P8Task *task)
{
    float basis[4][4];
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailGroup *group = &g_scene->group;
    SeededTrail *trail = &item->trail;

    if (item->remaining > 0) {
        item->remaining--;
    }

    if (item->remaining >= 0) {
        float t = (float)item->remaining / (float)item->duration;
        float passed = 1.0f - t;
        s32 i;
        for (i = 0; i < 3; i++) {
            pos[i] = item->end[i] * passed + item->start[i] * t;
        }
        pos[3] = 1.0f;
        reels_elem_spawn_particles(group->mode, pos);
        blitz_weapon_draw_mdc_underwater(item->angles, pos, 0x80);
        COPY_VEC(item->moving.trans.f, pos);
        if (item->remaining == 0) {
            s32 mode;
            reels_elem_hit_start_with_se(item, item->angles, group->mode);
            particle_mgr_free(&g_particle_mgr, &item->moving);
            mode = group->mode;
            if (mode == 0) {
                item->remaining--;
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
        COPY_VEC(pos, item->end);
    }

    if (group->mode == 0) {
        sceVu0UnitMatrix(basis);
        basis[2][2] = 0.2f;
        basis[1][1] = 0.2f;
        basis[0][0] = 0.2f;
        seeded_trail_draw_zbias(trail, basis, pos);
    }
}

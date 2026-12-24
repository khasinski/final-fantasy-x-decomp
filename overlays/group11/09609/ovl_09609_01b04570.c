#include "scene.h"
#include "vu0.h"

extern void sceVu0UnitMatrix(float (*)[4]);
extern void reels_elem_spawn_particles(s32, float *);
extern void reels_elem_hit_start_with_se(TrailFlight *, float *, s32);
extern void seeded_trail_draw(SeededTrail *, float (*)[4], float *);
extern void blitz_weapon_draw_mdc(float *, float *, s32);

void reels_elem_ball_flight_task_with_se(P8Task *task) {
    float mat[4][4];
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailGroup *blk = &g_scene->group;
    SeededTrail *sub = &item->trail;

    if (item->remaining > 0) {
        item->remaining--;
    }
    if (item->remaining >= 0) {
        float t = (float)item->remaining / (float)item->duration;
        float u = 1.0f - t;
        float *p280;
        s32 i;

        for (i = 0; i < 3; i++) {
            pos[i] = item->end[i] * u + item->start[i] * t;
        }
        pos[3] = 1.0f;
        p280 = item->angles;
        reels_elem_spawn_particles(blk->mode, pos);
        blitz_weapon_draw_mdc(p280, pos, 0x80);
        MMI_COPY_VEC_A3(item->moving.trans.f, pos);
        if (item->remaining == 0) {
            s32 mode;
            reels_elem_hit_start_with_se(item, p280, blk->mode);
            particle_mgr_free(&g_particle_mgr, &item->moving);
            mode = blk->mode;
            if (mode != 0) {
                blk->completed++;
                effect_task_free(task);
                return;
            }
            item->remaining--;
        }
    } else {
        if (sub->steps <= 0) {
            blk->completed++;
            effect_task_free(task);
            return;
        }
        sub->steps--;
        MMI_COPY_VEC_A3(pos, item->end);
    }

    if (blk->mode == 0) {
        sceVu0UnitMatrix(mat);
        mat[2][2] = 0.2f;
        mat[1][1] = 0.2f;
        mat[0][0] = 0.2f;
        seeded_trail_draw(sub, mat, pos);
    }
}

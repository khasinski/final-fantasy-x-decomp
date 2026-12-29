#include "shared/battle/overdrive/shot_scene_resources.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void reels_elem_ball_flight_task(P8Task *task) {
    EffectVec mat[4];
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailGroup *blk = &g_scene->group;
    SeededTrail *trail = &item->trail;
    s32 i;

    if (item->remaining > 0) {
        if (Sg_GetCurExecFrames() != 0) {
            item->remaining--;
        }
    }

    if (item->remaining >= 0) {
        float t = (float)item->remaining / (float)item->duration;
        for (i = 0; i < 3; i++) {
            pos[i] = item->end[i] * (1.0f - t) + item->start[i] * t;
        }
        pos[3] = 1.0f;

        if (Sg_GetCurExecFrames() != 0) {
            reels_elem_spawn_particles(blk->mode, pos);
        }
        blitz_weapon_draw_mdc(item->angles, pos, 0x80);
        MMI_COPY_VEC_A3_SRC_FIRST(item->moving.trans.f, pos);

        if (item->remaining == 0) {
            reels_elem_hit_start(item, item->angles, blk->mode);
            if (blk->mode != 0) {
                particle_mgr_free(&g_particle_mgr, &item->moving);
                blk->completed++;
                effect_task_free(task);
                return;
            }
            item->remaining--;
        }
    } else {
        if (trail->steps > 0) {
            if (Sg_GetCurExecFrames() != 0) {
                trail->steps--;
            }
            MMI_COPY_VEC_A3(pos, item->end);
        } else {
            blk->completed++;
            effect_task_free(task);
            return;
        }
    }

    if (blk->mode == 0) {
        sceVu0UnitMatrix(mat);
        mat[2].z = 0.2f;
        mat[1].y = 0.2f;
        mat[0].x = 0.2f;
        seeded_trail_draw_zbias_gated(trail, mat, pos);
    }
}

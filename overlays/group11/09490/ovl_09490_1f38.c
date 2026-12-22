#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void func_01B01F38(P8Task *arg0) {
    EffectVec mat[4];
    float pos[4];
    TrailFlight *item = arg0->arg.work;
    TrailGroup *blk = &D_01B0B398->group;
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
            func_01B01B58(blk->mode, pos);
        }
        func_01B04478(item->angles, pos, 0x80);
        MMI_COPY_VEC_A3_SRC_FIRST(item->moving.trans.f, pos);

        if (item->remaining == 0) {
            func_01B01E90(item, item->angles, blk->mode);
            if (blk->mode != 0) {
                particle_mgr_free(&D_01B0B2D0, &item->moving);
                blk->completed++;
                effect_task_free(arg0);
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
            effect_task_free(arg0);
            return;
        }
    }

    if (blk->mode == 0) {
        sceVu0UnitMatrix(mat);
        mat[2].z = 0.2f;
        mat[1].y = 0.2f;
        mat[0].x = 0.2f;
        func_01B03F18(trail, mat, pos);
    }
}

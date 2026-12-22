#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void func_01B01BB0(P8Task *arg0) {
    EffectVec mat[4];
    float pos[4];
    TrailGroup *blk = &D_01B0B398->group;
    SeededTrail *trail;

    if (blk->remaining > 0) {
        if (Sg_GetCurExecFrames() != 0) {
            blk->remaining--;
        }
    }

    trail = &blk->trail;
    func_01B03E00(pos);

    if (blk->remaining <= 0) {
        if (blk->mode == 0 && trail->steps > 0) {
            if (Sg_GetCurExecFrames() != 0) {
                trail->steps--;
            }
            MMI_COPY_VEC_A3(pos, blk->lastPosition);
        } else {
            effect_task_free(arg0);
            return;
        }
    } else {
        if (Sg_GetCurExecFrames() != 0) {
            func_01B01B58(blk->mode, pos);
        }
        MMI_COPY_VEC_A3(blk->lastPosition, pos);
    }

    if (blk->mode == 0) {
        sceVu0UnitMatrix(mat);
        mat[2].z = 0.2f;
        mat[1].y = 0.2f;
        mat[0].x = 0.2f;
        func_01B03F18(trail, mat, pos);
    }
}

void func_01B01CE8(SeededTrail *arg0) {
    seeded_trail_init(arg0, *particle_mgr_get_shape_anim(&D_01B0B2D0, 9));
    arg0->steps = 0x10;
    arg0->spacing = 1.0f;
    arg0->endScale = 0.5f;
    arg0->startColor.rgba[3] = 0x40;
}

#include "scene.h"
#include "vu0.h"

extern void sceVu0UnitMatrix(float (*)[4]);
extern void func_01B04188(s32, float *);
extern void func_01B069A8(float *);
extern void seeded_trail_init(SeededTrail *, ShapeAnimation *);
extern void func_01B06AC0(SeededTrail *, float (*)[4], float *);

void func_01B041E0(P8Task *task) {
    float mat[4][4];
    float pos[4];
    FlightScene *base = D_01B0DF78;
    TrailGroup *blk = &base->group;
    SeededTrail *sub;

    if (blk->remaining > 0) {
        blk->remaining--;
    }
    sub = &blk->trail;
    func_01B069A8(pos);
    if (blk->remaining <= 0) {
        if (blk->mode == 0 && sub->steps > 0) {
            sub->steps--;
            MMI_COPY_VEC_A3(pos, blk->lastPosition);
        } else {
            effect_task_free(task);
            return;
        }
    } else {
        func_01B04188(blk->mode, pos);
        MMI_COPY_VEC_A3(blk->lastPosition, pos);
    }

    if (blk->mode == 0) {
        sceVu0UnitMatrix(mat);
        mat[2][2] = 0.2f;
        mat[1][1] = 0.2f;
        mat[0][0] = 0.2f;
        func_01B06AC0(sub, mat, pos);
    }
}

void func_01B042D8(SeededTrail *sub) {
    seeded_trail_init(sub, *particle_mgr_get_shape_anim(&D_01B0DEB0, 0xA));
    sub->steps = 0x10;
    sub->spacing = 1.0f;
    sub->endScale = 0.5f;
    sub->startColor.rgba[3] = 0x40;
}

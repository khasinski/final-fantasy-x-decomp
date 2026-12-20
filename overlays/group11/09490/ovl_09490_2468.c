#include "trail_scene.h"
#include "vu0.h"
#include "ovl_resident.h"

extern s32 D_01B00A40[];
extern float D_01B00A50[];
extern void D_01B07978(P8PObj *);


static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void func_01B02468(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;

    func_01B07360(&D_01B0B2D0, sub, D_01B00A40[idx], 0, 0, &D_01B07978, D_01B00A50[idx]);
    copy_vec(item->impact.trans.f, item->end);
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = func_01B04838(item->target);
}

void func_01B02510(P8Task *arg0) {
    float pos[4];
    TrailFlight *item = arg0->arg.work;
    TrailVolley *blk = &D_01B0B398->volley;
    float t;
    s32 i;

    if (item->remaining > 0) {
        if (func_00116068() != 0) {
            item->remaining--;
        }
    }

    t = (float)item->remaining / (float)item->duration;
    for (i = 0; i < 3; i++) {
        pos[i] = item->end[i] * (1.0f - t) + item->start[i] * t;
    }
    pos[3] = 1.0f;

    func_01B04478(item->angles, pos, 0x80);
    __asm__ volatile("lq       $7, 0(%0)\n"
                     "sq       $7, 0(%1)"
                     :
                     : "r"(pos), "r"(item->moving.trans.f)
                     : "$7", "memory");

    if (item->remaining <= 0) {
        func_01B02468(item, item->angles, blk->mode);
        func_01B07828(&D_01B0B2D0, &item->moving);
        blk->completed++;
        func_01B07080(arg0);
    }
}

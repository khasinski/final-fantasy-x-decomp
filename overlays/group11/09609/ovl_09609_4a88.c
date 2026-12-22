#include "scene.h"
#include "vu0.h"
#include "externs.h"

extern s32 D_01B00CB0[];
extern float D_01B00CC0[];
extern s32 D_01B00CD0[];
extern void particle_apply_damage(P8PObj *);
extern u8 D_01B17DF0;
extern u8 D_01C03DD0;


void func_01B04A88(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;
    void *dst;

    particle_mgr_start(&D_01B0DEB0, sub, D_01B00CB0[idx], 0, 0, &particle_apply_damage, D_01B00CC0[idx]);
    dst = &sub->trans;
    MMI_COPY_VEC_A3_SRC_FIRST(dst, item->end);
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = func_01B073A8(item->target);
    if (item->unk51C == 0) {
        func_01B09608(&D_01C03DD0, D_01B00CD0[idx], dst, 0x100);
    }
    func_01B098A8(&D_01B17DF0, 1, 1);
}

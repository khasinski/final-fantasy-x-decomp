#include "scene.h"
#include "vu0.h"
#include "externs.h"

extern s32 D_01B00B58[];
extern s32 D_01B00B68[];
extern void particle_apply_damage(P8PObj *);
extern u8 D_01B17DF0;
extern u8 D_01C03DD0;


void func_01B04478(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;
    void *dst;

    particle_mgr_start(&D_01B0DEB0, sub, D_01B00B58[idx], 0, 0, &particle_apply_damage, 0.2f);
    dst = &sub->trans;
    MMI_COPY_VEC_A3(dst, item->end);
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = func_01B073A8(item->target);
    if (item->unk51C == 0) {
        func_01B09608(&D_01C03DD0, D_01B00B68[idx], dst, 0x100);
    }
    func_01B098A8(&D_01B17DF0, 1, 1);
}

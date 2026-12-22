#include "scene.h"
#include "vu0.h"
#include "externs.h"

extern s32 D_01B00B58[];
extern s32 D_01B00B68[];
extern void particle_apply_damage(P8PObj *);
extern u8 D_01B17DF0;
extern u8 D_01C03DD0;


void reels_elem_hit_start_with_se(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;
    void *dst;

    particle_mgr_start(&D_01B0DEB0, sub, D_01B00B58[idx], 0, 0, &particle_apply_damage, 0.2f);
    dst = &sub->trans;
    MMI_COPY_VEC_A3(dst, item->end);
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = effect_target_get_chr_id(item->target);
    if (item->unk51C == 0) {
        effect_se_3d_play(&D_01C03DD0, D_01B00B68[idx], dst, 0x100);
    }
    effect_vibrate_stream_play(&D_01B17DF0, 1, 1);
}

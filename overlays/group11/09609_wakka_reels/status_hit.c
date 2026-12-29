#include "shared/battle/overdrive/reels_scene_work.h"
#include "vu0.h"
#include "shared/draw/packet/packet_state.h"

extern s32 g_status_hit_particle_ids[];
extern float g_status_hit_scales[];
extern s32 g_status_hit_se_ids[];
extern void particle_apply_damage(P8PObj *);
extern u8 g_effect_oef2_data;
extern u8 g_tex_se_oef2_data;


void reels_status_hit_start_with_se(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;
    void *dst;

    particle_mgr_start(&g_particle_mgr, sub, g_status_hit_particle_ids[idx], g_status_hit_scales[idx], 0, 0, &particle_apply_damage);
    dst = &sub->trans;
    MMI_COPY_VEC_A3_SRC_FIRST(dst, item->end);
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = effect_target_get_chr_id(item->target);
    if (item->index == 0) {
        effect_se_3d_play(&g_tex_se_oef2_data, g_status_hit_se_ids[idx], dst, 0x100);
    }
    effect_vibrate_stream_play(&g_effect_oef2_data, 1, 1);
}

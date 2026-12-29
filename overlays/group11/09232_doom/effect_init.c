/* Effect 09232 (Doom): Init of the scene. It loads the character model 0x3015, which Death (09142) also uses, picks
 * the first target and finds out whether the Doom status will hit it. The scene is a list of seven timed entries:
 * darker screen, two particles, the model near the target, its fading out, and a particle on the target that is drawn
 * only if the status hits. If it misses, the result is applied at frame 0x8A. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "reaper_state.h"
#include "shared/battle/effect_api.h"
extern u8 g_work_mem[];
extern struct Oef2Hdr g_effect_oef2_data;
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_reaper_pos[];
extern u8 g_target_root_pos[];
extern u8 g_target_neg_z_axis[];
extern u8 g_tt_scene[];
extern u8 g_effect_timeline[];

extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_model_draw_work_buf;
extern u8 *g_reaper_mdc_buf;
extern int g_effect_id;
extern struct Oef2Hdr *g_effect_oef2;
extern void *g_sound_cue_0;
extern void *g_vibrate_bank;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_doom_inflicted;
extern int g_caster_id;
extern struct Chr *g_caster_chr;
extern int g_target_id;
extern struct Chr *g_target_chr;
extern float g_target_thickness;
extern float g_target_height;

extern void doom_compute_anchor_pos(void *, void *);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx);
}

static __inline__ void init_resources(int id, u8 **block1, u8 **block2,
                                     u8 **block3, int *id_slot)
{
    g_particle_heap_buf = g_work_mem;
    *block1 = g_particle_heap_buf + 0x80000;
    *block2 = *block1 + 0x80000;
    *block3 = *block2 + 0x80000;
    *id_slot = id;
    g_effect_oef2 = &g_effect_oef2_data;
}

int doom_effect_setup(int effect_id)
{
    float mat[4][4];
    int targetCount;
    int newStatus;
    u8 *p;

    init_resources(effect_id, &g_ppp_packet_buf, &g_model_draw_work_buf, &g_reaper_mdc_buf, &g_effect_id);
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_sound_cue_0, g_effect_oef2, 0);
    g_vibrate_bank = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    Ch_DataRead(0x3015);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    g_caster_id = MsGetEff2Chr(g_effect_id);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    p = MsGetTargetList(g_effect_id, &targetCount);
    g_target_id = *p;
    g_target_chr = MsGetChrHandle(g_target_id);
    Ch_GetRootGlobalMatrix(g_target_chr, mat);
    sceVu0CopyVector(g_target_neg_z_axis, mat[2]);
    sceVu0Normalize(g_target_neg_z_axis, g_target_neg_z_axis);
    sceVu0ScaleVectorXYZ(g_target_neg_z_axis, g_target_neg_z_axis, -1.0f);
    sceVu0CopyVector(g_target_root_pos, mat[3]);
    g_target_thickness = Ch_GetThicknessBtl(g_target_chr);
    g_target_height = Ch_GetFixHeight(g_target_chr);
    doom_compute_anchor_pos(g_reaper_pos, g_target_chr);
    MsGetDamageStatus(g_effect_id, g_target_id, 0, 0, &newStatus, 0, 0, 0);
    {
        s32 f = (newStatus >> BTL_ST2_DOOM) & 1;
        g_doom_inflicted = f;
    }
    timed_effect_ring_init_quiet(g_tt_scene, g_effect_timeline, 7);
    return 1;
}

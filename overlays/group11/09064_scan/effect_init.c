/* Effect 09064 (Scan): sets up four timelines: two with particles in front of the camera, one for screen blur and
 * darkening, and one for the Libra window (HP, stats, elements, immunities), which the player closes. If the target
 * gets or already has the Scan status, everybody in the battle but the targets is hidden and a draw hook
 * (before_draw.c) runs the timelines; otherwise scene_draw.c only applies the result and ends the effect. */
#include "common.h"
#include "ffx/oef2.h"

#include "shared/battle/resident_api.h"
#include "shared/particle/particle_resource_bindings.h"

extern u8 g_work_mem[], g_effect_oef2_data[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern void *g_unused_work_block;
extern void *g_effect_oef2;
extern int g_effect_id, g_target_count, g_blur_stop_layer, g_saved_focus_0, g_saved_focus_1, g_scan_success;
extern void *g_sound_cue_0, *g_target_chrs[], *g_target_weapon_chrs[];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_scan_reticle_tt_scene[], g_scan_ring_part_tt_scene[], g_scan_blur_tt_scene[], g_scan_libra_tt_scene[];
extern u8 g_scan_reticle_effect_timeline[], g_scan_ring_part_effect_timeline[], g_scan_blur_effect_timeline[], g_scan_libra_effect_timeline[];
extern u8 *g_target_ids;

extern void timed_effect_ring_init_quiet(void *, void *, int);
extern u8 *MsGetTargetLinkList(int, int *);
extern void *MsGetWeaponHandle(int, int);
extern int Sg_GetFocus(int);
extern int MsMenuBitStatus2(int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx);
}

static __inline__ void get_targets(u8 **slot, int id, int *count)
{
    *slot = MsGetTargetLinkList(id, count);
}

static __inline__ void init_resources(u8 **work, int id, void **middle, u8 *arena, int *id_slot, void **end, void **oef, u8 *oef_data)
{
    *work = arena;
    *middle = arena + 0x80000;
#ifdef FFX_EFFECT_JP
    *end = (u8 *)*middle + 0x80000;
#else
    *end = arena + 0x100000;
#endif
    *oef = oef_data;
    *id_slot = id;
}

int scan_ovl_init(int id)
{
    struct { int effect, target; } status;
    int flags[4] __attribute__((aligned(16)));
    int i;

    init_resources(&g_particle_heap_buf, id, &g_ppp_packet_buf, g_work_mem, &g_effect_id, &g_unused_work_block,
                   &g_effect_oef2, g_effect_oef2_data);
    op_oef2_set2((char *)g_effect_oef2_data);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_sound_cue_0, g_effect_oef2, 0);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init_quiet(g_scan_reticle_tt_scene, g_scan_reticle_effect_timeline, 1);
    timed_effect_ring_init_quiet(g_scan_ring_part_tt_scene, g_scan_ring_part_effect_timeline, 1);
    timed_effect_ring_init_quiet(g_scan_blur_tt_scene, g_scan_blur_effect_timeline, 3);
    timed_effect_ring_init_quiet(g_scan_libra_tt_scene, g_scan_libra_effect_timeline, 1);
    g_blur_stop_layer = 0;
    get_targets(&g_target_ids, g_effect_id, &g_target_count);
    for (i = 0; i < g_target_count; i++) {
        g_target_chrs[i] = MsGetChrHandle(g_target_ids[i]);
    }
    g_target_weapon_chrs[0] = MsGetWeaponHandle(*g_target_ids, 0);
    g_target_weapon_chrs[1] = MsGetWeaponHandle(*g_target_ids, 1);
    g_saved_focus_0 = Sg_GetFocus(0);
    g_saved_focus_1 = Sg_GetFocus(1);
    MsGetDamageStatus(g_effect_id, *g_target_ids, 0, 0, flags, 0, 0, 0);
    status.effect = flags[0] & 1;
    status.target = MsMenuBitStatus2(*g_target_ids) & 1;
    if (status.effect == 0 && status.target == 0) {
        g_scan_success = 0;
    } else {
        g_scan_success = 1;
    }
    return 1;
}

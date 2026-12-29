#include "common.h"
#include "ffx/op_timed.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"
extern void *g_target_weapon_chrs[2];
extern u32 g_before_wot_hook_id;
extern s32 g_target_count;
extern void *g_target_chrs[];
extern void *g_sound_cue_0;
extern s32 g_draw_call_count;
extern s32 g_scan_finished;
extern u8 g_scan_reticle_tt_scene[];
extern u8 g_scan_ring_part_tt_scene[];
extern u8 g_scan_blur_tt_scene[];
extern float g_pppCameraMatrix[4][4];
extern float g_pppScreenMatrix[4][4];

extern s32 timed_effect_ring_end_quiet(void *);
extern void scan_set_party_visible(s32);
extern int op_oef2_se_on(void *, s32, s32);

s32 scan_ovl_draw(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;

    if (g_scan_success == 0) {
        MsSetDamage(g_effect_id, -5, 0);
        MsEffectTerminate(g_effect_id);
        return 1;
    }

    if (g_scan_finished != 0) {
        s32 i;
        timed_effect_ring_end_quiet(g_scan_reticle_tt_scene);
        timed_effect_ring_end_quiet(g_scan_ring_part_tt_scene);
        timed_effect_ring_end_quiet(g_scan_blur_tt_scene);
        timed_effect_ring_end_quiet(g_scan_libra_tt_scene);
        op_func_before_wot_free(g_before_wot_hook_id);
        op_wot_triger(0);

        for (i = 0; i < g_target_count; i++) {
            Ch_DrawSetSituation(g_target_chrs[i], 0);
        }

        for (i = 0; i < 2; i++) {
            if (g_target_weapon_chrs[i] != 0) {
                Ch_DrawSetSituation(g_target_weapon_chrs[i], 0);
            }
        }

        scan_set_party_visible(1);
        MsEffectTerminate(g_effect_id);
        return 1;
    }

    if (g_draw_call_count == 0) {
        op_oef2_se_on(g_sound_cue_0, 64, 256);
    }
    g_draw_call_count++;
    return 1;
}

#include "common.h"
#include "ffx/op_timed.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"
extern s32 g_cue_done;
extern s32 g_ready_sent;
extern float g_target_radius_scale;
extern s32 g_scene_started;
extern s32 g_before_wot_hook_id;
extern s32 g_target_count;
struct Chr;
extern struct Chr *g_target_chrs[];
extern struct Chr *g_target_weapon_chrs[];
extern void scan_before_wot_draw_cb(void *first, void *second);
extern u8 g_target_center_pos[];
extern float g_target_neg_z_dir[];
extern float g_target_thickness;
extern float g_target_height;
extern float g_target_diagonal_scaled;

extern void MsGetChrCenterPos(s32 id, void *pos);
extern float Ch_GetThicknessBtlCam(struct Chr *chr);
extern void scan_set_party_visible(s32 visible);
extern u8 *MsGetTargetLinkList(s32 id, s32 *count);
extern double sqrt(double x);
#ifdef FFX_EFFECT_JP
extern void effect_debug_print_vec(char *, float *);
#endif

s32 scan_ovl_ready_update(void)
{
    float mtx[24];
    s32 cnt;
    s32 i;
    s32 j;
    u8 *p;

    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }

    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        g_cue_done++;
    }

    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 1);
    }

    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) > 0) {
            g_motion_ready++;
        } else {
            return 1;
        }
    }

    if (g_scan_success == 0) {
        return 1;
    }

    if (g_scene_started == 0) {
        g_before_wot_hook_id = op_func_before_wot_set(scan_before_wot_draw_cb, 0, 0, 0);
        op_wot_triger(1);

        for (i = 0; i < g_target_count; i++) {
            Ch_DrawSetSituation(g_target_chrs[i], 1);
        }

        for (i = 0; i < 2; i++) {
            if (g_target_weapon_chrs[i] != 0) {
                Ch_DrawSetSituation(g_target_weapon_chrs[i], 1);
            }
        }

        MsGetChrCenterPos(*g_target_ids, g_target_center_pos);
        g_target_thickness = Ch_GetThicknessBtlCam(g_target_chrs[0]);
        g_target_height = Ch_GetFixHeight(g_target_chrs[0]);
        Ch_GetRootGlobalMatrix(g_target_chrs[0], mtx);
        sceVu0CopyVector(g_target_neg_z_dir, &mtx[8]);
        sceVu0Normalize(g_target_neg_z_dir, g_target_neg_z_dir);
        sceVu0ScaleVectorXYZ(g_target_neg_z_dir, g_target_neg_z_dir, -1.0f);
#ifdef FFX_EFFECT_JP
        effect_debug_print_vec("target pos", (float *)g_target_center_pos);
        effect_debug_print_vec("target view_vec", g_target_neg_z_dir);
#endif
        scan_set_party_visible(0);

        p = MsGetTargetLinkList(g_effect_id, &cnt);
        for (j = 0; j < cnt; j++) {
            MsSetChrVisible(p[j], 1);
        }

        g_scene_started++;
    }

    if (g_scene_started != 0) {
        g_target_diagonal_scaled = (float)sqrt(g_target_thickness * g_target_thickness + g_target_height * g_target_height) * g_target_radius_scale;
    }

    return 1;
}

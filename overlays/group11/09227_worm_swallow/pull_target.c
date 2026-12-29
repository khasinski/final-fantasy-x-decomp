#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/attack/swallow_scene_globals.h"
extern int g_cue_done;
extern int g_ready_sent;

struct Chr;
extern struct Chr *g_target_chr;
extern s16 g_target_spin_angle;
extern s16 g_target_spin_speed;
extern float g_target_org_mtx[4][4];
extern float g_target_base_mtx[4][4];

extern void swallow_eval_pull_pos(float *, float);
extern void sceVu0InterVector(float *, float *, float *, float);

int swallow_ready_and_pull_step(void)
{
    float rotMtx[4][4];
    float vec40[4];
    float vec50[4];
    float vec60[4];
    float pad70[16];
    int t;
    float f;

    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(g_effect_id) != 0) {
            return 0;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) <= 0) {
            return 0;
        }
        g_motion_ready++;
    }

    if (g_effect_frame == 0x83) {
        MsEffectSetMotion(g_caster_id, 0xB2);
    }

    t = g_effect_frame - 0xBF;
    if ((u32)t < 0x47) {
        if (t == 0) {
            MsEffectSetMotion(g_target_id, 0x80);
        } else if (t == 0x1E) {
            MsEffectSetMotion(g_target_id, 0x81);
        }

        pppGetRotMatrixZ(rotMtx, g_target_spin_angle);
        sceVu0MulMatrix(g_target_org_mtx, g_target_base_mtx, rotMtx);
        vec40[0] = vec40[2] = 0.0f;
        vec40[1] = g_target_half_height;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, g_target_org_mtx, vec40);
        vec40[1] -= g_target_half_height;
        sceVu0ScaleVector(g_target_org_mtx[0], g_target_org_mtx[0], 0.01f);
        sceVu0ScaleVector(g_target_org_mtx[1], g_target_org_mtx[1], 0.01f);
        sceVu0ScaleVector(g_target_org_mtx[2], g_target_org_mtx[2], 0.01f);

        if (t < 0x1E) {
            f = (float)t;
            f /= 30.0f;
            swallow_eval_pull_pos(vec60, g_pull_distance);
            sceVu0InterVector(vec50, vec60, g_target_start_pos, f);
        } else if (t < 0x32) {
            swallow_eval_pull_pos(vec50, g_pull_distance);
        } else if (t >= 0x46) {
            if (t == 0x46) {
                MsSetChrVisible(g_target_id, 0);
                return 0;
            }
        } else {
            f = (float)(t - 0x32);
            f /= 20.0f;
            f *= f;
            swallow_eval_pull_pos(vec60, g_pull_distance);
            sceVu0InterVector(vec50, g_swallow_pos, vec60, f);
        }

        if (vec50[1] > g_target_start_pos[1]) {
            vec50[1] = g_target_start_pos[1];
        } else if (g_target_saved_shadow_mode == -1) {
            g_target_saved_shadow_mode = Ch_SetShadowMode(g_target_chr, 0);
        }

        g_target_org_mtx[3][0] = vec50[0] + vec40[0];
        g_target_org_mtx[3][1] = vec50[1] + vec40[1];
        g_target_org_mtx[3][2] = vec50[2] + vec40[2];
        Ch_SetOrgMatrix(g_target_chr, g_target_org_mtx);
        g_target_spin_speed += 0x80;
        g_target_spin_angle += g_target_spin_speed;
    }
    return 0;
}

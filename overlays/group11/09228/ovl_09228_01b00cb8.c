/* Effect 09228 (Regurgitate): Moves the characters, once per frame. The caster plays its motion, the first target
 * becomes visible again at the midpoint of two bones of the caster, flies out tumbling and lands. Then it bounces
 * back to its old place, throws up debris particles and takes the damage. ovl_09228_01b013d8.c draws the four
 * particles of the scene and ends it. Counterpart of Swallow (09227). */
#include "scene.h"

s32 regurgitate_ready_and_motion_step(void)
{
    Vec4 v0 __attribute__((aligned(16)));
    Vec4 v1 __attribute__((aligned(16)));
    Mat4 tmpMtx;
    Mat4 rotMtx;
    s32 frame;
    s32 t0;
    s32 t1;
    s32 t2;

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

    if (g_effect_frame == 0x47) {
        MsEffectSetMotion(g_caster_id, 0xB8);
    } else if (g_effect_frame == 0x10E) {
        MsEffectEndMotion(g_caster_id, 0);
    }

    frame = g_effect_frame;
    t2 = frame - 0xF1;
    t1 = frame - 0xDD;
    t0 = frame - 0x83;
    if (t0 >= 0 || t1 >= 0 || t2 >= 0) {
        if (t0 >= 0) {
            Ch_ElemGetPos(g_caster_chr, 0xA8, 0, &v0);
            Ch_ElemGetPos(g_caster_chr, 0xEB, 0, &v1);
            SetBoneMidpoint(g_mouth_pos, &v0, &v1);

            Ch_ElemGetMatrix(g_caster_chr, 0x2D, &g_spit_mtx);
            sceVu0ScaleVector(g_spit_mtx[0], g_spit_mtx[0], 100.0f);
            sceVu0ScaleVector(g_spit_mtx[1], g_spit_mtx[1], 100.0f);
            sceVu0ScaleVector(g_spit_mtx[2], g_spit_mtx[2], 100.0f);

            if (g_windup_part.slotIndex != 0) {
                pppGetRotMatrixZ(tmpMtx, 0x4000);
                sceVu0MulMatrix(g_windup_mtx, g_spit_mtx, tmpMtx);
                pppGetRotMatrixX(tmpMtx, -0x4000);
                sceVu0MulMatrix(g_windup_mtx, g_windup_mtx, tmpMtx);
                pppGetRotMatrixZ(tmpMtx, 0x8000);
                sceVu0MulMatrix(g_windup_mtx, g_windup_mtx, tmpMtx);
                *(u_long128 *)g_windup_mtx[3] = *(u_long128 *)g_mouth_pos;
            }
            if (g_spit_part.slotIndex != 0) {
                pppGetRotMatrixZ(tmpMtx, 0x4000);
                sceVu0MulMatrix(g_spit_mtx, g_spit_mtx, tmpMtx);
                *(u_long128 *)g_spit_mtx[3] = *(u_long128 *)g_mouth_pos;
            }
        }

        if (t1 == 0) {
            MsSetChrVisibleAppear(g_target_id, 1);
            *(u_long128 *)g_launch_pos = *(u_long128 *)g_mouth_pos;
            sceVu0InterVector(g_landing_pos, g_target_home_pos, g_launch_pos, 0.7f);
            g_landing_pos[1] = g_target_home_pos[1];
            sceVu0SubVector(tmpMtx[0], g_target_home_pos, g_launch_pos);
            tmpMtx[0][1] = 0.0f;
            sceVu0Normalize(tmpMtx[0], tmpMtx[0]);
            sceVu0ScaleVector(g_debris_emit_offset, tmpMtx[0], 20.0f);
            sceVu0UnitMatrix(g_landing_mtx);
            *(u_long128 *)g_landing_mtx[3] = *(u_long128 *)g_landing_pos;
            g_landing_mtx[3][1] -= 0.1f;
            g_landing_mtx[3][3] = 1.0f;
            MsEffectSetMotion(g_target_id, 0x22);
        }
        if ((u32)t1 < 0x14) {
            float ft = (float)t1 / 20.0f + 0.1f;
            float ft2;
            float y;

            sceVu0UnitMatrix(g_flight_mtx);
            sceVu0InterVector(g_flight_mtx[3], g_landing_pos, g_launch_pos, ft);
            ft2 = ft * ft;
            g_flight_mtx[3][3] = 1.0f;
            g_flight_mtx[3][1] = (g_landing_pos[1] - g_launch_pos[1]) * ft2 + g_launch_pos[1];
            if (t1 == 0x13) {
                MsEffectSetMotion(g_target_id, 0x49);
            }
            pppGetRotMatrixX(rotMtx, g_target_spin_angle);
            sceVu0MulMatrix(g_target_org_mtx, g_target_base_mtx, rotMtx);
            tmpMtx[1][0] = tmpMtx[1][2] = 0.0f;
            tmpMtx[1][1] = g_target_pivot_height * 100.0f;
            tmpMtx[1][3] = 1.0f;
            sceVu0ApplyMatrix(tmpMtx[1], g_target_org_mtx, tmpMtx[1]);
            y = tmpMtx[1][1] - g_target_pivot_height;
            tmpMtx[1][1] = y;
            g_target_org_mtx[3][0] = g_flight_mtx[3][0] + tmpMtx[1][0];
            g_target_org_mtx[3][1] = g_flight_mtx[3][1] + y + g_target_pivot_height * (1.0f - ft2);
            g_target_org_mtx[3][2] = g_flight_mtx[3][2] + tmpMtx[1][2];
            g_target_org_mtx[3][3] = 1.0f;
            Ch_SetOrgMatrix(g_target_chr, g_target_org_mtx[0]);
        }

        if ((u32)t2 < 0x14) {
            float ft = (float)t2 / 20.0f;
            float s = eff_sin_t[((u32)(s32)(ft * ft * 98304.0f) >> 4) & 0xFFF];
            float inv2;

            if (s < 0.0f) {
                s = -s;
            }
            sceVu0CopyMatrix(g_target_org_mtx, g_target_base_mtx);
            ft = 1.0f - ft;
            inv2 = ft * ft;
            sceVu0InterVector(g_target_org_mtx[3], g_landing_pos, g_target_home_pos, inv2);
            tmpMtx[2][0] = g_target_org_mtx[3][0] + g_debris_emit_offset[0];
            tmpMtx[2][1] = g_target_org_mtx[3][1];
            tmpMtx[2][2] = g_target_org_mtx[3][2] + g_debris_emit_offset[2];
            regurgitate_debris_emit(tmpMtx[2], 2, 15.0f, (float)((ft + 0.1) * 0.2));
            g_target_org_mtx[3][1] -= s * inv2 * 10.0f;
            if (t2 == 0xA) {
                MsSetDamage(g_effect_id, -5, 6);
            }
        } else if (t2 == 0x14) {
            Ch_SetOrgMatrix(g_target_chr, 0);
            MsEffectSetMotion(g_target_id, 0x4A);
        }
    }

    g_target_spin_angle -= 0x1000;
    return 0;
}


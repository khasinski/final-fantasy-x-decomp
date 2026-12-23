#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09242
 * Load base: 0x01B00000, .text: 0x01B00508..0x01B00CA8 (1952 bytes, 9 functions)
 */
#include "oef_overlay.h"

extern T6_PrOps D_01B00040[];
extern int D_01B004F0;
extern int D_01B004F4;
extern int D_01B004F8;
extern void *D_01B00CC0;
extern int D_01B00CC4;
extern Slot80 D_01B00CD0;
extern u8 D_01B00D10[];
extern HeapMgr D_01B00D50;
extern u8 D_01B00D80[];
extern u8 D_01C00D80[];
extern int D_01D00D80;
extern int D_01D00D84;
extern int D_01D00D88;
extern struct Chr *D_01D00D8C;
extern struct Chr *D_01D00D90;
extern float D_01D00DA0[4];
extern float D_01D00DB0[4];
extern HeapCfg D_01D00DD0;
extern Oef2Hdr D_01D089F0;

void self_destruct_load_resources(Oef2Hdr *res)
{
    int i;

    op_oef2_set2(res);
    for (i = 0; i < res->cnt[2]; i++) {
        op_oef2_texture_load(op_oef2_a_get(res, 2, i), 1);
    }
    for (i = 0; i < res->cnt[3]; i++) {
        op_oef2_clut_load(op_oef2_a_get(res, 3, i), 1);
    }
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    D_01B00CC0 = op_oef2_a_get(res, 6, 0);
}

int self_destruct_init(int eff_id)
{
    float dir[4];
    float ofs[4];
    int targetCount;
    float width;

    D_01B00CC4 = eff_id;
    D_01D00D84 = MsGetEff2Chr(eff_id);
    D_01D00D88 = *MsGetTargetList(D_01B00CC4, &targetCount);
    D_01D00D8C = MsGetChrHandle(D_01D00D84);
    D_01D00D90 = MsGetChrHandle(D_01D00D88);
    MsGetChrPos(D_01D00D88, D_01D00DB0);
    MsGetChrPos(D_01D00D84, D_01D00DA0);
    sceVu0SubVector(dir, D_01D00DA0, D_01D00DB0);
    sceVu0Normalize(dir, dir);
    width = MsGetChrWidth(D_01D00D84);
    sceVu0ScaleVector(ofs, dir, width);
    D_01D00DB0[0] += ofs[0];
    D_01D00DB0[1] += ofs[1] + MsGetChrHeight(D_01D00D88) * 0.5f;
    D_01D00DB0[2] += ofs[2];
    D_01D00D80 = 16;
    self_destruct_load_resources(&D_01D089F0);
    _pppInitData(&D_01D00DD0, D_01B00040);
    pppInitEnv(&D_01B00D50, &D_01D00DD0, D_01B00D80, 0x100000);
    g_PppCurrentHeapMgr = &D_01B00D50;
    _pppStartPart(&D_01B00CD0, 0x1000, PARTICLE_PART(D_01D00DD0.parts, 0), 1);
    D_01B00CD0.pose.angles[0] = 0;
    D_01B00CD0.pose.angles[1] = 0;
    D_01B00CD0.pose.angles[2] = 0;
    D_01B00CD0.pose.angles[3] = 1;
    D_01B00CD0.pose.scale[0] = 0.8f;
    D_01B00CD0.pose.scale[1] = 0.8f;
    D_01B00CD0.pose.scale[2] = 0.8f;
    D_01B00CD0.pose.scale[3] = 0.8f;
    return 0;
}

int func_01B007D0(void)
{
    return 0;
}

int func_01B007D8(void)
{
    return 0;
}

void self_destruct_draw_flash(int frame, int in_frames, int out_frames, u32 color, u32 max_alpha)
{
    u32 alpha;

    if (frame <= in_frames) {
        alpha = (frame * max_alpha) / in_frames;
    } else {
        frame -= in_frames;
        if (frame >= out_frames) {
            return;
        }
        alpha = max_alpha - (frame * max_alpha + max_alpha) / (out_frames + 1);
    }
    g_pppPacketPtr = op_flash_ot(g_pppPacketPtr, color | (alpha << 24), 72, 0);
}

int self_destruct_ready_and_motion_step(void)
{
    float pos[4];
    int t;

    if (D_01B004F0 == 0) {
        if (op_et_cue_busy_check(D_01B00CC4) != 0) {
            return 0;
        }
        D_01B004F0++;
    }
    if (D_01B004F4 == 0) {
        D_01B004F4 = 1;
        MsEffectReady(D_01B00CC4, 0);
    }
    if (D_01B004F8 == 0) {
        if (MsEffectMotionLevel(D_01B00CC4) <= 0) {
            return 0;
        }
        D_01B004F8++;
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    if (D_01D00D80 == 16) {
        MsEffectSetMotion(D_01D00D84, 176);
    }
    t = D_01D00D80 - 30;
    if (t == 0) {
        Ch_EnBodyHit(D_01D00D8C, 0);
        Ch_EnBodyHit(D_01D00D90, 0);
        MsEffectSetMotion(D_01D00D84, 177);
    }
    if ((u32)t < 39) {
        float ratio = (eff_sin_t[(((u32)((t << 15) / 38 + 0x4000) >> 4) & 0xFFF)] + 1.0) * 0.5;

        sceVu0InterVector(pos, D_01D00DA0, D_01D00DB0, ratio);
        MsSetChrPos(D_01D00D84, pos);
        if (t == 38) {
            Ch_SetMotionSpeed(D_01D00D8C, 0);
            Ch_ElemGetPos(D_01D00D8C, 36, 0, (struct Vec4 *)D_01B00D10);
            Ch_SetShadeCol(D_01D00D8C, 1.0f, 0.5f, 0.5f, 15);
        }
    } else if (D_01D00D80 == 85) {
        op_oef2_se_on(D_01B00CC0, 64, 256);
        Ch_SetHideEffect(D_01D00D8C, 1);
        MsSetDamage(D_01B00CC4, -5, 0);
    }
    return 0;
}

int self_destruct_update(void)
{
    int t = D_01D00D80 - 83;

    if (D_01B004F8 == 0) {
        return 0;
    }
    if (t >= 0) {
        BindParticleResources(&D_01B00D50, &D_01D00DD0);
        g_PppCurrentHeapMgr = &D_01B00D50;
        MsCopyScreenMatrix(g_pppScreenMatrix);
        MsCopyCameraMatrix(g_pppCameraMatrix);
        pppSetMatrix(&D_01B00CD0);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &D_01B00D50;
        g_pppPacketPtr = D_01C00D80;
        if (_pppRunPart(&D_01B00CD0, PARTICLE_STEP_CALLBACKS) != 0) {
            Ch_EnBodyHit(D_01D00D8C, 1);
            Ch_EnBodyHit(D_01D00D90, 1);
            Ch_SetMotionSpeed(D_01D00D8C, 256);
            Ch_SetShadeCol(D_01D00D8C, 1.0f, 1.0f, 1.0f, 0);
            MsEffectEndMotion(D_01D00D84, 1);
            MsEffectTerminate(D_01B00CC4);
        }
        self_destruct_draw_flash(t, 5, 10, 0x808080, 128);
    }
    if (g_pppUpdatePaused == 0) {
        D_01D00D80++;
    }
    return 0;
}

int func_01B00C98(void)
{
    return 0;
}

void func_01B00CA0(void)
{
}

#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09744
 * Load base: 0x01B00000, .text: 0x01B00508..0x01B00B10 (1544 bytes, 10 functions)
 */
#include "oef_overlay.h"

extern T6_PrOps D_01B00040[];
extern int D_01B004F0;
extern int D_01B004F4;
extern int D_01B004F8;
extern int D_01B00B40;
extern void *D_01B00B44;
extern Slot80 D_01B00B50;
extern HeapMgr D_01B00BD0;
extern u8 D_01B00C00[];
extern u8 D_01C00C00[];
extern int D_01D00C00;
extern int D_01D00C04;
extern int D_01D00C08;
extern struct Chr *D_01D00C0C;
extern struct Chr *D_01D00C10;
extern void *D_01D00C30;
extern HeapCfg D_01D00C50;
extern u8 D_01D1E710[];

void extract_cue_resources(void *res)
{
    void **p = &D_01B00B44;

    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
    *p = op_oef2_a_get(res, 6, 0);
}

void particle_slot_start_transform(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &D_01B00BD0;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01D00C50.parts, id), 1);
    o->pose.angles[0] = (int)rx;
    o->pose.angles[1] = (int)ry;
    o->pose.position.x = x;
    o->pose.angles[2] = (int)rz;
    o->pose.position.y = y;
    o->pose.position.z = z;
    o->pose.scale[0] = sx;
    o->pose.scale[1] = sy;
    o->pose.scale[2] = sz;
    o->pose.position.w = 1.0f;
    o->slotIndex = 1;
    o->pose.angles[3] = 1;
    o->pose.scale[3] = 1.0f;
}

void particle_slot_update_active(Slot80 *o)
{
    if (o->slotIndex != 0) {
        pppSetMatrix(o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &D_01B00BD0;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

int extract_power_init(int eff_id)
{
    int targetCount;
    int size;
    void **p30 = &D_01D00C30;

    D_01B00B40 = eff_id;
    D_01D00C04 = MsGetEff2Chr(eff_id);
    D_01D00C08 = *MsGetTargetList(D_01B00B40, &targetCount);
    D_01D00C0C = MsGetChrHandle(D_01D00C04);
    D_01D00C10 = MsGetChrHandle(D_01D00C08);
    D_01D00C00 = -1;
    extract_cue_resources(D_01D1E710);
    _pppInitData(&D_01D00C50, D_01B00040);
    pppInitEnv(&D_01B00BD0, &D_01D00C50, D_01B00C00, 0x100000);
    particle_slot_start_transform(&D_01B00B50, 3, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.04f, 0.04f, 0.04f);
    Ch_OptposGet(D_01D00C10, 16, &D_01B00B50.pose.position.x);
    D_01B00B50.pose.position.w = 1.0f;
    Ch_ClutCreate(D_01D00C10);
    size = op_chara_hsv_size_get(D_01D00C10);
    *p30 = pppMemAlloc(&D_01B00BD0.main, &D_01B00BD0.sub, size + 0x400);
    op_chara_hsv_make(D_01D00C10, *p30);
    return 0;
}

int func_01B00890(void)
{
    return 0;
}

int func_01B00898(void)
{
    return 0;
}

#define SHARED_FN chr_hsv_fade_step
#include "shared/func_01B008A0_09744.inc.c"
#undef SHARED_FN

int extract_power_update(void)
{
    if (D_01B004F0 == 0) {
        if (op_et_cue_busy_check(D_01B00B40) != 0) {
            return 0;
        }
        D_01B004F0++;
    }
    if (D_01B004F4 == 0) {
        D_01B004F4 = 1;
        MsEffectReady(D_01B00B40, 1);
    }
    if (D_01B004F8 == 0) {
        if (MsEffectMotionLevel(D_01B00B40) <= 0) {
            return 0;
        }
        D_01B004F8++;
    }
    if (D_01D00C00 < 0) {
        if ((MsGetChrMotionSignal(D_01B00B40) & 1) == 0) {
            return 0;
        }
        op_oef2_se_on(D_01B00B44, 64, 256);
        MsSetDamage(D_01B00B40, -5, 0);
        D_01D00C00 = 0;
    }
    op_chara_hsv_make(D_01D00C10, D_01D00C30);
    chr_hsv_fade_step(D_01D00C10, D_01D00C30, D_01D00C00, 0, 15, 0, 64);
    chr_hsv_fade_step(D_01D00C10, D_01D00C30, D_01D00C00, 15, 30, 64, 0);
    return 0;
}

int extract_power_draw(void)
{
    if (D_01B004F8 == 0 || D_01D00C00 < 0) {
        return 0;
    }
    g_pppPacketPtr = D_01C00C00;
    g_PppCurrentHeapMgr = &D_01B00BD0;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    particle_slot_update_active(&D_01B00B50);
    if (D_01B00B50.slotIndex == 0) {
        Ch_ClutDispose(D_01D00C10);
        MsEffectTerminate(D_01B00B40);
    }
    D_01D00C00++;
    return 0;
}

int func_01B00B00(void)
{
    return 0;
}

void func_01B00B08(void)
{
}

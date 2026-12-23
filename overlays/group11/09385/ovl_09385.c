#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "ffx/types.h"
#include "ffx/script_slot.h"
/* EE Battle-Effect Overlay: group 0x11, file 09385
 * Load base: 0x01B00000, .text: 0x01B00698..0x01B01220 (11 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

void sceVu0ApplyMatrix(void *dst, const void *matrix, const void *src);

typedef struct V3 { float x, y, z; } V3;
extern T6_PrOps D_01B00040[];
extern int D_01B0063C;
extern int D_01B00640;
extern int D_01B00644;
extern PartCallback D_01B00630[];
extern V3 D_01B00650;
extern V3 D_01B00660;
extern V3 D_01B00670;
extern V3 D_01B00680;
extern int D_01B01230;
extern Slot80 D_01B01240;
extern Slot80 D_01B012C0;
extern Slot80 D_01B01340;
extern Slot80 D_01B013C0;
extern Slot80 D_01B01440;
extern Slot80 D_01B014C0;
extern HeapMgr D_01B01540;
extern int D_01B0156C;
extern void *D_01B01570;
extern void *D_01B01574;
extern int D_01B01578;
extern int D_01B0157C;
extern int D_01B01580;
extern int D_01B01584;
extern int D_01B01588;
extern int D_01B0158C;
extern int D_01B01590;
extern int D_01B01594;
extern float D_01B015C0[16];
extern HeapCfg D_01B01610;
extern u8 D_01B18910[];
extern u8 D_01B18920[];
extern u8 D_01B98D10[];

struct Chr;
struct Vec4;
/* DEBT(TYPE): original caller requires this return convention for register allocation. */
int func_00107428_i(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out) __asm__("Ch_ElemGetPos");
void Ch_GetPos(void *chr, float *x, float *y, float *z);
void pppGetRotMatrixY(float *mtx, int angle);
#define ROW_SCALE(row, f, ki) \
    OVL_SCALE_XYZ_VF9(row, f, ki)

void particle_slot_start_transform(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &D_01B01540;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B01610.parts, id), 1);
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
        g_PppCurrentHeapMgr = &D_01B01540;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

void oef2_cue_tex_and_sound_100(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
}

int gagazet_seymour_init(int eff_id)
{
    D_01B01230 = eff_id;
    func_00266F40();
    D_01B01570 = AtelGetCharHandleFromBindPC2(7);
    D_01B01574 = AtelGetCharHandleFromBindPC2(20);
    oef2_cue_tex_and_sound_100(D_01B18920);
    D_01B0156C = D_01B01578 = D_01B0157C = D_01B01580 = D_01B01588 = D_01B0158C = D_01B01590 = 0;
    return 0;
}

int func_01B00910(void)
{
    return 0;
}

int func_01B00918(void)
{
    return 0;
}

int gagazet_seymour_ready_poll(void)
{
    u8 pad[0x50];

    if (D_01B0063C == 0) {
        if (op_et_cue_busy_check(D_01B01230) != 0) {
            return 0;
        }
        D_01B0063C++;
    }
    if (D_01B00640 == 0) {
        D_01B00640 = 1;
        MsEffectReady(D_01B01230, 0);
    }
    if (D_01B00644 == 0) {
        if (MsEffectMotionLevel(D_01B01230) <= 0) {
            return 0;
        }
        D_01B00644++;
    }
    return 0;
}

void gagazet_seymour_midpoint_cb(struct ScriptWork *obj, void *context)
{
    float a[4];
    float b[4];
    float *out = (float *)obj->data;

    Ch_ElemGetPos(D_01B01574, 19, 0, (struct Vec4 *)a);
    Ch_ElemGetPos(D_01B01574, 35, 0, (struct Vec4 *)b);
    a[0] = (a[0] + b[0]) * 0.5f;
    a[1] = (a[1] + b[1]) * 0.5f;
    a[2] = (a[2] + b[2]) * 0.5f;
    a[3] = 1.0f;
    sceVu0ApplyMatrix(out, D_01B015C0, a);
}

int gagazet_seymour_update(void)
{
    if (D_01B00644 == 0) {
        return 0;
    }
    if (D_01B0156C == 0) {
        _pppInitData(&D_01B01610, D_01B00040);
        pppInitEnv(&D_01B01540, &D_01B01610, D_01B18910, 0x80000);
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    ((int (*)(void *))MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B98D10;
    if (AtelGetEffectFlag(4)) {
        float a[4];
        float b[4];
        if (D_01B01584 == 0 && D_01B01594 == 0) {
            particle_slot_start_transform(&D_01B014C0, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.121998f, 0.121998f, 0.121998f);
            D_01B01594 = 1;
        }
        func_00107428_i(D_01B01574, 19, 0, (struct Vec4 *)a);
        func_00107428_i(D_01B01574, 35, 0, (struct Vec4 *)b);
        D_01B014C0.pose.position.x = (a[0] + b[0]) * 0.5f + D_01B00670.x;
        D_01B014C0.pose.position.y = (a[1] + b[1]) * 0.5f + D_01B00670.y;
        D_01B014C0.pose.position.z = (a[2] + b[2]) * 0.5f + D_01B00670.z;
        particle_slot_update_active(&D_01B014C0);
        particle_slot_update_active(&D_01B01340);
        if (g_pppUpdatePaused == 0) {
            D_01B01584++;
        }
    } else if (AtelGetEffectFlag(3)) {
        if (D_01B01580 == 0 && D_01B01590 == 0) {
            particle_slot_start_transform(&D_01B01440, 5, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.45f, 0.45f, 0.45f);
            D_01B00630[2] = gagazet_seymour_midpoint_cb;
            D_01B01590 = 1;
        }
        func_00107428_i(D_01B01570, 35, 0, &D_01B01340.pose.position);
        D_01B01340.pose.position.x += D_01B00650.x;
        D_01B01340.pose.position.y += D_01B00650.y;
        D_01B01340.pose.position.z += D_01B00650.z;
        func_00107428_i(D_01B01570, 35, 0, &D_01B01440.pose.position);
        D_01B01440.pose.position.x += D_01B00660.x;
        D_01B01440.pose.position.y += D_01B00660.y;
        D_01B01440.pose.position.z += D_01B00660.z;
        pppGetRotMatrixY(D_01B015C0, -D_01B01440.pose.angles[1]);
        {
            float inv;
            int ki;
            inv = 1.0f / D_01B01440.pose.scale[0];
            ROW_SCALE(&D_01B015C0[0], inv, ki);
            D_01B015C0[12] = -D_01B01440.pose.position.x * inv;
            inv = 1.0f / D_01B01440.pose.scale[1];
            ROW_SCALE(&D_01B015C0[4], inv, ki);
            D_01B015C0[13] = -D_01B01440.pose.position.y * inv;
            inv = 1.0f / D_01B01440.pose.scale[2];
            ROW_SCALE(&D_01B015C0[8], inv, ki);
            D_01B015C0[14] = -D_01B01440.pose.position.z * inv;
        }
        pppCallObjectCallbacks(&D_01B01440, D_01B00630, 0);
        particle_slot_update_active(&D_01B01440);
        particle_slot_update_active(&D_01B01340);
        particle_slot_update_active(&D_01B012C0);
        if (g_pppUpdatePaused == 0) {
            D_01B01580++;
        }
    } else if (AtelGetEffectFlag(2)) {
        if (D_01B0157C == 0 && D_01B0158C == 0) {
            particle_slot_start_transform(&D_01B012C0, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.03f, 0.03f, 0.03f);
            Ch_GetPos(D_01B01570, &D_01B012C0.pose.position.x, &D_01B012C0.pose.position.y, &D_01B012C0.pose.position.z);
            particle_slot_start_transform(&D_01B01340, 3, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.03f, 0.03f, 0.03f);
            particle_slot_start_transform(&D_01B013C0, 4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.038f, 0.038f, 0.038f);
            D_01B0158C = 1;
        }
        if (D_01B0157C >= 20) {
            particle_slot_update_active(&D_01B012C0);
        }
        if (D_01B0157C >= 70) {
            func_00107428_i(D_01B01570, 35, 0, &D_01B013C0.pose.position);
            D_01B013C0.pose.position.x += D_01B00680.x;
            D_01B013C0.pose.position.y += D_01B00680.y;
            D_01B013C0.pose.position.z += D_01B00680.z;
            particle_slot_update_active(&D_01B013C0);
        }
        if (D_01B0157C >= 80) {
            func_00107428_i(D_01B01570, 35, 0, &D_01B01340.pose.position);
            D_01B01340.pose.position.x += D_01B00650.x;
            D_01B01340.pose.position.y += D_01B00650.y;
            D_01B01340.pose.position.z += D_01B00650.z;
            particle_slot_update_active(&D_01B01340);
        }
        particle_slot_update_active(&D_01B01240);
        if (g_pppUpdatePaused == 0) {
            D_01B0157C++;
        }
    } else if (AtelGetEffectFlag(1)) {
        if (D_01B01578 == 0 && D_01B01588 == 0) {
            particle_slot_start_transform(&D_01B01240, 0, -60.875988f, -10.102066f, -56.469658f, 0.0f, 0.0f, 0.0f, 0.073f, 0.073f, 0.073f);
            D_01B01588 = 1;
        }
        particle_slot_update_active(&D_01B01240);
        if (g_pppUpdatePaused == 0) {
            D_01B01578++;
        }
    }
    if (D_01B01584 == 50) {
        MsEffectTerminate(D_01B01230);
    }
    if (g_pppUpdatePaused == 0) {
        D_01B0156C++;
    }
    return 0;
}

int func_01B01210(void)
{
    return 0;
}

void func_01B01218(void)
{
}

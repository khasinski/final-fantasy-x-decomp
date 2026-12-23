#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09543
 * Load base: 0x01B00000, .text: 0x01B00450..0x01B00C58 (2056 bytes, 12 functions)
 */
#include "oef_overlay.h"

typedef struct OefChrPartGroup {
    void *chr;             /* 0x000 */
    int pad04[3];          /* 0x004 */
    Slot80 parts[5];   /* 0x010..0x290 */
} OefChrPartGroup;

extern T6_PrOps D_01B00040[];
extern int D_01B00428[5];
extern int D_01B0043C;
extern int D_01B00440;
extern int D_01B00444;
extern int D_01B00C60;
extern HeapMgr D_01B00C68;
extern OefChrPartGroup D_01B00CA0[2];
extern int D_01B011C0;
extern int D_01B011C4;
extern int D_01B011C8;
extern HeapCfg D_01B011E0;
extern u8 D_01B03650[];
extern u8 D_01B03660[];
extern u8 D_01B83A50[];

void particle_slot_start_transform(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &D_01B00C68;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B011E0.parts, id), 1);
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
        g_PppCurrentHeapMgr = &D_01B00C68;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

void luca_machina_load_resources(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
}

void luca_machina_group_init(OefChrPartGroup *grp, int chr_id)
{
    int i;

    grp->chr = AtelGetCharHandleFromBindPC2(chr_id);
    for (i = 0; i < 5; i++) {
        grp->parts[i].slotIndex = 0;
    }
}

void luca_machina_group_update(OefChrPartGroup *grp)
{
    float m0[4][4];
    float m1[4][4];
    float unused[4];
    Slot80 *part;
    HeapMgr *heap;
    int i;

    for (i = 0; i < 5; i++) {
        part = &grp->parts[i];
        if (part->slotIndex != 0) {
            if (i < 3) {
                Ch_ElemGetMatrix(grp->chr, D_01B00428[i], m0);
                m0[3][0] = m0[3][1] = m0[3][2] = 0.0f;
                m0[3][3] = 1.0f;
                pppGetRotMatrixX(m1, 0x8000);
                sceVu0MulMatrix(m0, m0, m1);
                sceVu0ScaleVector(&g_pppWorldMatrix[0], m0[0], part->pose.scale[0]);
                sceVu0ScaleVector(&g_pppWorldMatrix[16], m0[1], part->pose.scale[1]);
                sceVu0ScaleVector(&g_pppWorldMatrix[32], m0[2], part->pose.scale[2]);
                Ch_ElemGetPos(grp->chr, D_01B00428[i], 0, (struct Vec4 *)&g_pppWorldMatrix[48]);
                sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                heap = &D_01B00C68;
                sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                g_PppCurrentHeapMgr = heap;
                if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                    part->slotIndex = 0;
                }
            } else {
                Ch_ElemGetPos(grp->chr, D_01B00428[i], 0, &part->pose.position);
                particle_slot_update_active(part);
            }
        }
    }
}

int luca_machina_init(int eff_id)
{
    D_01B00C60 = eff_id;
    func_00266F40();
    luca_machina_group_init(&D_01B00CA0[0], 20);
    luca_machina_group_init(&D_01B00CA0[1], 21);
    luca_machina_load_resources(D_01B03660);
    D_01B011C0 = D_01B011C4 = D_01B011C8 = 0;
    return 0;
}

int func_01B008C0(void)
{
    return 0;
}

int func_01B008C8(void)
{
    return 0;
}

int luca_machina_ready_and_trigger_step(void)
{
    float unused[20];
    OefChrPartGroup *grp;
    int i;

    if (D_01B0043C == 0) {
        if (op_et_cue_busy_check(D_01B00C60) != 0) {
            return 0;
        }
        D_01B0043C++;
    }
    if (D_01B00440 == 0) {
        D_01B00440 = 1;
        MsEffectReady(D_01B00C60, 0);
    }
    if (D_01B00444 == 0) {
        if (MsEffectMotionLevel(D_01B00C60) <= 0) {
            return 0;
        }
        D_01B00444++;
    }
    if (D_01B011C4 == 0) {
        D_01B011C4 = 1;
        _pppInitData(&D_01B011E0, D_01B00040);
        pppInitEnv(&D_01B00C68, &D_01B011E0, D_01B03650, 0x80000);
    }
    if (AtelGetEffectFlag(0) != 0) {
        if (g_pppUpdatePaused != 0) {
            return 0;
        }
        D_01B011C8++;
    }
    if (g_pppUpdatePaused != 0) {
        return 0;
    }
    if (D_01B011C8 == 1) {
        grp = D_01B00CA0;
        for (i = 0; i < 2; i++, grp++) {
            particle_slot_start_transform(&grp->parts[0], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.16f, 0.16f, 0.16f);
            particle_slot_start_transform(&grp->parts[1], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.16f, 0.16f, 0.16f);
            particle_slot_start_transform(&grp->parts[2], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.16f, 0.16f, 0.16f);
        }
    } else if (D_01B011C8 == 30) {
        grp = D_01B00CA0;
        for (i = 0; i < 2; i++, grp++) {
            particle_slot_start_transform(&grp->parts[3], 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.05f, 0.05f, 0.05f);
            particle_slot_start_transform(&grp->parts[4], 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.05f, 0.05f, 0.05f);
        }
    } else if (D_01B011C8 == 100) {
        MsEffectTerminate(D_01B00C60);
    }
    return 0;
}

int luca_machina_update(void)
{
    if (D_01B00444 == 0) {
        return 0;
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    ((int (*)(void *))MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B83A50;
    luca_machina_group_update(&D_01B00CA0[0]);
    luca_machina_group_update(&D_01B00CA0[1]);
    if (g_pppUpdatePaused == 0) {
        D_01B011C0++;
    }
    return 0;
}

int func_01B00C48(void)
{
    return 0;
}

void func_01B00C50(void)
{
}

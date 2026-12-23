#include "particle_runtime.h"
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09527
 * Load base: 0x01B00000, .text: 0x01B005F8..0x01B011D0 (9 functions)
 */
#include "oef_overlay.h"
#include "vu0_overlay.h"

int func_002EF240(const char *format, ...); /* printf */

/* DEBT(REG): keep the double constant in a1 for the following conversion.
 * DEBT(FAKE): reproduce the assembler load macro with an explicit $at pair. */
#define DK(sym) ({ double _k; \
    OVL_LD_CONST_A1(_k, sym); _k; })

extern T6_PrOps D_01B00040[];
extern int D_01B005E0;
extern int D_01B005E4;
extern int D_01B005E8;
extern char D_01B011D8[];
extern char D_01B011F0[];
extern int D_01B01230;
extern Slot80 D_01B01240;
extern Slot80 D_01B012C0;
extern Slot80 D_01B01340;
extern Slot80 D_01B013C0;
extern Slot80 D_01B01440;
extern Slot80 D_01B014C0;
/* 8-byte constants */
extern double D_01B01200, D_01B01208, D_01B01210, D_01B01218, D_01B01220;
extern HeapMgr D_01B01540;
extern int D_01B0156C;
extern void *D_01B01570;
extern int D_01B01574;
extern int D_01B01578;
extern int D_01B0157C;
extern int D_01B01580;
extern int D_01B01584;
extern int D_01B01588;
extern float D_01B01590[3];
extern float D_01B015A0[3];
extern HeapCfg D_01B015C0;
extern u8 D_01B06480[];
extern u8 D_01B06490[];
extern u8 D_01B86880[];

void Ch_GetPos(void *chr, float *x, float *y, float *z);
void oef2_cue_tex_and_sound_100(void *res);
void oblitzerator_dust_slot_update(Slot80 *o, int bone, float dx);

void oef2_cue_tex_and_sound_100(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
    op_oef2_sound_cue_multi(res, 0, 1000, 0x100);
}

int oblitzerator_dust_init(int eff_id)
{
    D_01B01230 = eff_id;
    func_00266F40();
    func_002EF240(D_01B011D8);
    D_01B01570 = AtelGetCharHandleFromBindPC2(20);
    func_002EF240(D_01B011F0, D_01B01570);
    oef2_cue_tex_and_sound_100(D_01B06490);
    D_01B0156C = D_01B01574 = D_01B01578 = D_01B0157C = D_01B01580 = D_01B01584 = D_01B01588 = 0;
    return 0;
}

int func_01B006D8(void)
{
    return 0;
}

int func_01B006E0(void)
{
    return 0;
}

int oblitzerator_dust_ready_poll(void)
{
    float unused[20];

    if (D_01B005E0 == 0) {
        if (op_et_cue_busy_check(D_01B01230) != 0) {
            return 0;
        }
        D_01B005E0++;
    }
    if (D_01B005E4 == 0) {
        D_01B005E4 = 1;
        MsEffectReady(D_01B01230, 0);
    }
    if (D_01B005E8 == 0) {
        if (MsEffectMotionLevel(D_01B01230) > 0) {
            D_01B005E8++;
        }
    }
    return 0;
}

void oblitzerator_dust_slot_update(Slot80 *o, int bone, float dx)
{
    if (o->slotIndex != 0) {
        o->pose.angles[2] = 0;
        o->pose.angles[1] = 0;
        o->pose.angles[0] = 0;
        o->pose.scale[2] = 0.25f;
        o->pose.scale[1] = 0.25f;
        o->pose.scale[0] = 0.25f;
        o->pose.scale[3] = 1.0f;
        Ch_ElemGetPos(D_01B01570, bone, 0, &o->pose.position);
        o->pose.position.x -= dx;
        o->pose.position.y -= 4.0f;
        o->pose.position.z -= 6.0f;
        pppSetMatrix(o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &D_01B01540;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

int oblitzerator_dust_update(void)
{
    float a[4];
    float b[4];
    Slot80 *part;
    PppPdt *pd;
    float x, y, z;

    if (D_01B005E8 == 0) {
        return 0;
    }
    if (D_01B0156C == 0) {
        _pppInitData(&D_01B015C0, D_01B00040);
        pppInitEnv(&D_01B01540, &D_01B015C0, D_01B06480, 0x80000);
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    ((int (*)(void *))MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B86880;
    if (AtelGetEffectFlag(2) != 0) {
        if (D_01B0157C == 0 && D_01B01588 == 0) {
            g_PppCurrentHeapMgr = &D_01B01540;
            _pppAllFreePObject(&D_01B01340);
            g_PppCurrentHeapMgr = &D_01B01540;
            _pppStartPart(&D_01B013C0, 0x1000, PARTICLE_PART(D_01B015C0.parts, 0), 1);
            pd = PARTICLE_PART(D_01B015C0.parts, 4);
            D_01B013C0.slotIndex = 1;
            D_01B013C0.pose.angles[2] = 0;
            D_01B013C0.pose.angles[1] = 0;
            D_01B013C0.pose.angles[0] = 0;
            D_01B013C0.pose.scale[2] = 0.1f;
            D_01B013C0.pose.scale[1] = 0.1f;
            D_01B013C0.pose.scale[3] = 1.0f;
            D_01B013C0.pose.scale[0] = 0.1f;
            D_01B013C0.pose.position.w = 1.0f;
            g_PppCurrentHeapMgr = &D_01B01540;
            _pppStartPart(&D_01B01440, 0x1000, pd, 1);
            D_01B01440.slotIndex = 1;
            D_01B01440.pose.position.w = 1.0f;
            g_PppCurrentHeapMgr = &D_01B01540;
            _pppStartPart(&D_01B014C0, 0x1000, PARTICLE_PART(D_01B015C0.parts, 4), 1);
            D_01B014C0.slotIndex = 1;
            D_01B014C0.pose.position.w = 1.0f;
            D_01B01588 = 1;
        }
        part = &D_01B013C0;
        if (part->slotIndex != 0) {
            Ch_ElemGetPos(D_01B01570, 52, 0, (struct Vec4 *)a);
            Ch_ElemGetPos(D_01B01570, 58, 0, (struct Vec4 *)b);
            x = (a[0] + b[0]) * 0.5f;
            y = (a[1] + b[1]) * 0.5f;
            z = (a[2] + b[2]) * 0.5f;
            part->pose.position.x = x;
            part->pose.position.y = y;
            part->pose.position.z = z;
            pppSetMatrix(part);
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &D_01B01540;
            if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                part->slotIndex = 0;
            }
        }
        if (D_01B0157C >= 58) {
            oblitzerator_dust_slot_update(&D_01B01440, 12, -2.0f);
            oblitzerator_dust_slot_update(&D_01B014C0, 8, 2.0f);
        }
        if (g_pppUpdatePaused == 0) {
            D_01B0157C++;
        }
    } else if (AtelGetEffectFlag(1) != 0) {
        if (D_01B01578 == 0 && D_01B01584 == 0) {
            g_PppCurrentHeapMgr = &D_01B01540;
            _pppAllFreePObject(&D_01B01240);
            g_PppCurrentHeapMgr = &D_01B01540;
            _pppAllFreePObject(&D_01B012C0);
            Ch_ElemGetPos(D_01B01570, 21, 0, (struct Vec4 *)D_01B015A0);
            g_PppCurrentHeapMgr = &D_01B01540;
            _pppStartPart(&D_01B01340, 0x1000, PARTICLE_PART(D_01B015C0.parts, 1), 1);
            D_01B01340.slotIndex = 1;
            D_01B01340.pose.angles[2] = 0;
            D_01B01584++;
            D_01B01340.pose.angles[0] = 0;
            D_01B01340.pose.scale[2] = 0.13333334f;
            D_01B01340.pose.scale[1] = 0.13333334f;
            D_01B01340.pose.angles[1] = -8192;
            D_01B01340.pose.scale[3] = 1.0f;
            D_01B01340.pose.scale[0] = 0.13333334f;
            D_01B01340.pose.position.x = D_01B015A0[0] - 6.0f;
            D_01B01340.pose.position.y = D_01B015A0[1];
            D_01B01340.pose.position.z = D_01B015A0[2] - 2.0f;
            D_01B01340.pose.position.w = 1.0f;
        }
        if (D_01B01578 >= 10) {
            part = &D_01B01340;
            if (part->slotIndex != 0) {
                pppSetMatrix(part);
                sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                g_PppCurrentHeapMgr = &D_01B01540;
                if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                    part->slotIndex = 0;
                }
            }
        }
        if (g_pppUpdatePaused == 0) {
            D_01B01578++;
        }
    } else if (AtelGetEffectFlag(0) != 0) {
        if (D_01B01574 <= 80) {
            if (D_01B01574 == 0 && D_01B01580 == 0) {
                Ch_GetPos(D_01B01570, &D_01B01590[0], &D_01B01590[1], &D_01B01590[2]);
                g_PppCurrentHeapMgr = &D_01B01540;
                _pppStartPart(&D_01B01240, 0x1000, PARTICLE_PART(D_01B015C0.parts, 2), 1);
                g_PppCurrentHeapMgr = &D_01B01540;
                pd = PARTICLE_PART(D_01B015C0.parts, 3);
                D_01B01240.pose.position.w = 1.0f;
                D_01B01240.slotIndex = 1;
                D_01B01240.pose.angles[2] = 0;
                D_01B01240.pose.angles[1] = 0;
                D_01B01240.pose.angles[0] = 0;
                D_01B01240.pose.scale[2] = 0.0800000057f;
                D_01B01240.pose.scale[1] = 0.0800000057f;
                D_01B01240.pose.scale[3] = 1.0f;
                D_01B01240.pose.scale[0] = 0.0800000057f;
                _pppStartPart(&D_01B012C0, 0x1000, pd, 1);
                D_01B012C0.pose.angles[1] = 16384;
                D_01B012C0.pose.angles[2] = 0;
                D_01B012C0.pose.angles[0] = 0;
                D_01B012C0.pose.scale[2] = 0.0779999942f;
                D_01B012C0.pose.scale[1] = 0.0779999942f;
                D_01B012C0.pose.scale[0] = 0.0779999942f;
                D_01B012C0.pose.scale[3] = 1.0f;
                D_01B012C0.slotIndex = 1;
                D_01B012C0.pose.position.x = D_01B01590[0] - 17.399979f - 10.628233f + DK(D_01B01200) + DK(D_01B01208) + DK(D_01B01210);
                D_01B012C0.pose.position.y = D_01B01590[1] - 31.336260f + 0.19133700f + 9.9999914f + DK(D_01B01218) + DK(D_01B01220);
                D_01B01580 = 1;
                D_01B012C0.pose.position.w = 1.0f;
                D_01B012C0.pose.position.z = D_01B01590[2] - 20.799959f - 5.9981050f + 5.8668389f + 8.3676453f - 3.8651199f;
            }
            part = &D_01B01240;
            if (part->slotIndex != 0) {
                Ch_ElemGetPos(D_01B01570, 14, 0, &part->pose.position);
                part->pose.position.x += -1.0f;
                part->pose.position.y += -3.0f;
                part->pose.position.z += -2.0f;
                pppSetMatrix(part);
                sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                g_PppCurrentHeapMgr = &D_01B01540;
                if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                    part->slotIndex = 0;
                }
            }
            if (D_01B01574 >= 60) {
                part = &D_01B012C0;
                if (part->slotIndex != 0) {
                    pppSetMatrix(part);
                    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
                    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
                    g_PppCurrentHeapMgr = &D_01B01540;
                    if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                        part->slotIndex = 0;
                    }
                }
            }
        }
        if (g_pppUpdatePaused == 0) {
            D_01B01574++;
        }
    }
    if (D_01B0157C == 140) {
        MsEffectTerminate(D_01B01230);
    }
    D_01B0156C++;
    return 0;
}

int func_01B011C0(void)
{
    return 0;
}

void func_01B011C8(void)
{
}

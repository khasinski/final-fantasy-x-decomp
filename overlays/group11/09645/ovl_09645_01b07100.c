#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    u8 pad30[0xB20];
    u8 fB50[0x100];
    u8 fC50[0x150];
    u8 fDA0[0x20];
    float fDC0[4];
    u8 fDD0[0x20];
    float fDF0[4];
    u8 padE00[0x1BE8];
    u32 w29E8;
    float f29EC;
    float f29F0;
    u32 pad29F4;
    s32 w29F8;
} Work7100;

typedef struct {
    void *f00;
    Work7100 *f04;
} Arg7100;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} VecObj7100;

typedef struct {
    u8 pad00[0x2C];
    u32 flags;
    u8 pad30[8];
} SeObj7100;

extern void *D_01B00730;
extern void *D_01B00734;
extern u8 D_01B00860[];
extern u8 D_01B00B30[];
extern u8 D_01B00BB0[];
extern u8 D_01B01220[];
extern void *D_01B01F74;
extern VecObj7100 D_01B01F80;
extern s32 D_01B02004;
extern float D_01B020B0[16];
extern void *D_01B0213C;
extern VecObj7100 D_01B02410;
extern u8 D_01B02470[];
extern float D_01B024C0[16];
extern VecObj7100 D_01B02680;
extern SeObj7100 D_01B02AF0[];
extern u8 D_01B150A0[];
extern void *D_01B150CC;

struct Chr;
extern void *Ch_Allocate(s32 id);
extern s8 Ch_SetShadowMode(struct Chr *chr, int v);
extern void Ch_ResetMotion(void *);
extern int Ch_SetHideEffect(void *, s32);
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void Ch_SetSysMotion(void *, s32, s32);
extern void Ch_MotionSetHokan(void *, s32);
extern void op_et_bindeff(void *);

extern void func_01B0EC30(void *);
extern void func_01B0E1B0(void *);
extern void func_01B10BA8(void *);
extern void func_01B12D08(void *);
extern void func_01B12498(void *);
extern void func_01B12460(void *);
extern void func_01B0A900(void *);
extern void func_01B0A7F8(void *);
extern void EgoListItm_unlink(void *);

void unused_anima_summon_scene_task(Arg7100 *a0) {
    Work7100 *s5 = a0->f04;
    u8 *p2830 = D_01B02830;
    void *msg[10];
    void *arg1;
    void *arg2;
    void *arg3;

    s5->f29EC += 1.0f / 30.0f;
    s5->f29F0 += 1.0f / 30.0f;
    s5->w29F8++;

again:
    switch (s5->w29E8) {
    case 0:
        s5->w29E8 = 0x36;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */

    case 0x36:
        ChN_ReadSystemMGRP(0x300F, 1);
        D_01B00BAC = Ch_Allocate(0x300F);
        Ch_SetShadowMode(D_01B00BAC, 0);
        Ch_ResetMotion(D_01B00BAC);
        Ch_EnClip(D_01B00BAC, 0);
        Ch_SetHideEffect(D_01B00BAC, 1);
        Ch_SetOrgMatrix(D_01B00BAC, D_01B020B0);
        D_01B02680.f20 = 100.0f;
        D_01B02680.f24 = 0.0f;
        D_01B02680.f28 = -50.0f;
        Ch_SetHideEffect(D_01B00BAC, 0);
        Ch_SetSysMotion(D_01B00BAC, 1, 0xB2);
        Ch_MotionSetHokan(D_01B00BAC, 0);
        msg[0] = s5;
        msg[1] = &D_01B01F80;
        func_01B0EC30(msg);
        s5->f20 = 0.0f;
        s5->f24 = 3.0f;
        s5->f28 = 0.0f;
        s5->f2C = 0.0f;
        MsSetChrVisible(D_01B00740, 1);
        Ch_SetSysMotion(D_01B02400, 1, 0xC9);
        Ch_MotionSetHokan(D_01B02400, 0);
        Ch_SetOrgMatrix(D_01B02400, D_01B024C0);
        D_01B02410.f2C *= 4.0f;
        s5->w29F8 = 0;
        s5->w29E8++;
        s5->f29F0 = 0.0f;

    case 0x37:
    {
        float tmp;
        msg[0] = s5->fDA0;
        msg[1] = D_01B00B30;
        func_01B0E1B0(msg);
        sceVu0CopyVector(s5->fDC0, D_01B00BB0);
        tmp = s5->fDC0[1] - 3.5f;
        msg[0] = s5->fDD0;
        msg[1] = D_01B00B30;
        s5->fDC0[1] = tmp;
        func_01B0E1B0(msg);
        {
            float f10 = 1.0f;
            void **p;
            register float f035 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *t8f0;
            u8 *t8c0;
            u8 *c50 = s5->fC50;
            p = &msg[4];
            f035 = 0.35f;
            __asm__("" : "+r"(p), "+f"(f035) : "f"(f10), "r"(c50)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            t8f0 = D_01B008F0;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(void * volatile *)&msg[4] = c50;
            t8c0 = D_01B008C0;
            *(volatile float *)&s5->fDF0[2] = f10;
            *(volatile float *)&s5->fDF0[3] = f035;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                register void **a0p __asm__("$4") = p; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p[1] = D_01B00B30;
                p[2] = t8f0;
                msg[7] = s5->fDA0;
                p[4] = t8c0;
                msg[9] = s5->fDD0;
                s5->fDF0[1] = f10;
                s5->fDF0[0] = f10;
                func_01B10BA8(a0p);
            }
        }
        msg[0] = s5->fB50;
        msg[1] = D_01B00B70;
        msg[2] = s5->fC50;
        msg[3] = D_01B150CC;
        msg[4] = D_01B150A0;
        msg[5] = (void *)2;
        func_01B12D08(msg);
        s5->w29E8++;
    }

    case 0x38:
    {
        SeObj7100 *se0;
        SeObj7100 *se5;
        msg[0] = D_01B01220;
        msg[1] = D_01B00B30;
        msg[2] = D_01B008F0;
        msg[3] = D_01B025F0;
        msg[4] = D_01B02470;
        msg[5] = D_01B00890;
        func_01B10BA8(msg);
        s5->f24 = 0.0f;
        D_01B0213C = D_01B01220;
        D_01B02004 = 0;
        D_01B01F74 = D_01B00860;
        D_01B01F80.f20 = D_01B02410.f20 * 2.0f;
        D_01B01F80.f28 = D_01B02410.f28 * 15.0f;
        D_01B01F80.f24 = D_01B02410.f24 * -317.0f;
        Ch_SetSysMotion(D_01B00BAC, 1, 0xB1);
        Ch_MotionSetHokan(D_01B00BAC, 0);
        s5->w29F8 = 0;
        se0 = &D_01B02AF0[0];
        se5 = &D_01B02AF0[5];
        msg[0] = se0;
        msg[1] = D_01B00B30;
        msg[2] = s5->fC50;
        msg[3] = D_01B00860;
        msg[4] = D_01B00734;
        msg[5] = (void *)0;
        func_01B12498(msg);
        se0->flags |= 6;
        msg[0] = se0;
        msg[1] = (void *)0;
        func_01B12460(msg);
        msg[0] = se5;
        msg[1] = D_01B00B30;
        msg[2] = s5->fC50;
        msg[3] = D_01B00860;
        msg[4] = D_01B00734;
        msg[5] = (void *)1;
        func_01B12498(msg);
        se5->flags |= 6;
        msg[0] = se5;
        msg[1] = (void *)0;
        func_01B12460(msg);
        op_oef2_tex_clut_cue_multi(D_01B00730, 0xC, 0xC, 2);
        s5->w29E8++;
        s5->f29F0 = 0.0f;
    }

    case 0x39:
        if (s5->f29F0 < 1.2f) {
            break;
        }
        D_01B00B2C = 0x46;
        s5->w29E8++;
    case 0x3A:
        if (s5->f29F0 < 4.45f) {
            break;
        }
        s5->f28 = -0.4f;
        s5->f24 = -1.0f;
        s5->w29E8 = 0x46;
        break;

    case 0x46:
        op_et_bindeff(D_01B02400);
        D_01B00B2C = 0x50;
        s5->w29E8++;
        s5->f29F0 = 0.0f;
        break;

    case 0x47:
    {
        SeObj7100 *se1;
        if (s5->w29F8 < 0xB2) {
            break;
        }
        D_01B00B2C = 0x6E;
        Ch_SetSysMotion(D_01B02400, 1, 0xC8);
        Ch_MotionSetHokan(D_01B02400, 0);
        se1 = &D_01B02AF0[1];
        msg[0] = se1;
        msg[1] = D_01B00B30;
        msg[2] = s5->fC50;
        msg[3] = D_01B00860;
        msg[4] = D_01B00734;
        msg[5] = (void *)2;
        func_01B12498(msg);
        se1->flags |= 6;
        msg[0] = se1;
        msg[1] = (void *)0;
        func_01B12460(msg);
        s5->w29E8 = 0x50;
        s5->w29F8 = 0;
        break;
    }

    case 0x50:
        if (s5->w29F8 < 0x7E) {
            break;
        }
        s5->w29E8 = 0x2710;
    case 0x2710:
        D_01B00B2C = 0x2710;
        s5->w29E8++;
    case 0x2711:
        Ch_ResetMotion(D_01B02400);
        arg1 = p2830;
        func_01B0A900(&arg1);
        arg2 = p2830;
        func_01B0A7F8(&arg2);
        arg3 = a0->f00;
        EgoListItm_unlink(&arg3);
        break;
    }
}

#include "common.h"
#include "p6_messages.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *task;
    u8 *work;
} TaskArg63B8;

extern void *D_01B00668;
extern u8 D_01B00B00[];
extern u8 D_01B00CB0[];
extern u8 D_01B00F80[];
extern u8 D_01B01000[];
extern u8 D_01B012E0[];
extern u8 D_01B01490[];

extern void energy_ray_short_beam_start(void *, void *);
extern void EgoLookAng_init(void *);
extern void func_01B0C280(void *);
extern void func_01B0C388(void *);
extern void func_01B0FC38(void *);
extern void func_01B107A0(void *);
extern void func_01B12030(void *);
extern void func_01B14760(void *);
extern void func_01B14798(void *);
extern void EgoListItm_unlink(void *);

void energy_ray_short_scene_task(TaskArg63B8 *s2) {
    EgoMessages6 args;
    void *m30[1];
    void *m34[1];
    void *m38[1];
    void *m3C[1];
    void *m40[1];
    u8 *s4 = s2->work;
    u8 *dstPtr;

    *(float *)(s4 + 0x18) += 1.0f / 30.0f;
    switch (*(u8 *)(s4 + 0x1C)) {
    case 0: {
        void *tex = op_oef2_a_get(D_01B00668, 5, 0);
        TkSetVibrateStream(7, 1, tex);
        *(float *)(s4 + 0x18) = 0.0f;
        *(u8 *)(s4 + 0x1C) = 1;
    }
    case 1:
        *(u8 *)(s4 + 0x1C) = 2;
    case 2: {
        u8 *s1 = s4 + 0x390;
        args[0] = s1;
        args[1] = D_01B00A78;
        func_01B0FC38(args);

        {
            void **p = &args[P6_SECOND];
            u8 *dF80 = D_01B00F80;
            args[P6_SECOND] = s4 + 0x3C0;
            dstPtr = dF80;
            p[3] = dstPtr;
            *(float *)(s4 + 0x3B0) = 1.0f;
            *(float *)(s4 + 0x3B4) = 1.0f;
            *(float *)(s4 + 0x3B8) = 1.0f;
            *(float *)(s4 + 0x3BC) = 0.6f;
            *(volatile void **)&p[1] = D_01B00A78;
            {
                /* DEBT(REG): Preserve v0 for the third argument while loading the fifth. */
                register u8 *d830 __asm__("$2") = D_01B00830;
                u8 *d800 = D_01B00800;
                *(volatile void **)&p[2] = d830;
                *(volatile void **)&p[4] = d800;
            }
            args[P6_SECOND + 5] = s1;
            func_01B12030(p);
        }

        *(u8 *)(s4 + 0x1C) = 3;
    }
    case 3: {
        float *pB00 = (float *)D_01B00B00;
        float f;
        float c1 = 76.0f;
        float c2 = 0.1f;
        s32 v4;
        f = pB00[9];
        v4 = 4;
        pB00[9] = f - c1;
        *(float *)(s4 + 0x64) = c2;
        dstPtr = s4 + 0x1C;
        *dstPtr = v4;
    }
    case 4: {
        u8 *p110 = s4 + 0x110;
        u8 *pE0 = s4 + 0xE0;
        args[0] = p110;
        args[1] = D_01B00A78;
        func_01B107A0(args);

        args[0] = pE0;
        args[1] = D_01B00A78;
        func_01B0FC38(args);

        *(float *)(s4 + 0x100) = 1.0f;
        *(float *)(s4 + 0x104) = 1.0f;
        *(float *)(s4 + 0x108) = 1.0f;
        *(float *)(s4 + 0x10C) = 0.13f;

        {
            void **p = args;
            p[0] = s4 + 0x140;
            p[1] = D_01B00A78;
            p[2] = D_01B00830;
            p[3] = D_01B01000;
            p[4] = p110;
            p[5] = pE0;
            func_01B12030(p);
        }

        *(u8 *)(s4 + 0x28C) = 1;
        args[0] = s4 + 0x80;
        args[1] = p110;
        args[2] = D_01B00CB0;
        args[3] = D_01B01000;
        EgoLookAng_init(args);

        *(float *)(s4 + 0xC4) = 1.0f;
        *(float *)(s4 + 0xC8) = 1.0f;
        *(float *)(s4 + 0xCC) = 1.0f;
        *(u8 *)(s4 + 0x1C) = 5;
        break;
    }
    case 5: {
        u8 *p140 = s4 + 0x140;
        energy_ray_short_beam_start(s4 + 0x620, p140);
        {
            void **p = args;
            p[0] = D_01B01490;
            p[1] = D_01B00A78;
            p[2] = p140;
            p[3] = D_01B007A0;
            p[4] = D_01B00668;
            p[5] = (void *)2;
            func_01B14798(p);
        }
        args[0] = D_01B01490;
        args[1] = 0;
        func_01B14760(args);
        *(u8 *)(s4 + 0x1C) += 1;
        break;
    }
    case 6: {
        u8 *p0 = D_01B012E0;
        u8 *p1 = p0 + 0xA0;
        m30[0] = p0;
        func_01B0C388(m30);
        m34[0] = p0;
        func_01B0C280(m34);
        m38[0] = p1;
        func_01B0C388(m38);
        m3C[0] = p1;
        func_01B0C280(m3C);
        m40[0] = s2->task;
        EgoListItm_unlink(m40);
        break;
    }
    }
}

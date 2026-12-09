/* tu_174 0x1a4fc8-0x1a5358: medium; rcfxWind (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/g2.h"

#include "vu0.h"

typedef struct {
    float x, y, z, w;
} WindVec;

void func_001A4FC8(void *arg0, void *arg1)
{
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg1;
    s32 i;
    u32 b18 = *(u32 *)(b + 0x18);

    for (i = 0; i < *(s32 *)(a + 0x1C); i++) {
        u32 src = ((*(s32 **)(a + 0x20))[i] << 4) + b18;
        u32 dst = (i * 16) + *(u32 *)(a + 0x24);
        VU0_LQC2(31, 0, src);
        VU0_SQC2(31, 0, dst);
        if (*(s32 *)(a + 0x34) != 0) {
            func_0018F038(&(*(WindVec **)(a + 0x28))[i], &(*(WindVec **)(a + 0x24))[i], *(void **)(a + 0x34));
        } else {
            u32 d2 = (i * 16) + *(u32 *)(a + 0x28);
            u32 s2 = (i * 16) + *(u32 *)(a + 0x24);
            VU0_LQC2(31, 0, s2);
            VU0_SQC2(31, 0, d2);
        }
        {
            u32 d3 = (i * 16) + *(u32 *)(a + 0x2C);
            u32 s3 = (i * 16) + *(u32 *)(a + 0x28);
            VU0_LQC2(31, 0, s3);
            VU0_SQC2(31, 0, d3);
            __asm__ volatile("" : : "r"(d3), "r"(s3));
        }
    }
    *(float *)(a + 0x30) = *(float *)b;
}

void func_001A50B8(void *arg0, void *arg1)
{
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg1;
    WindVec tmp0;
    WindVec tmp1;
    u32 p28 = *(u32 *)(a + 0x28);
    u32 p2C = *(u32 *)(a + 0x2C);
    u32 p24 = *(u32 *)(a + 0x24);
    void *p34 = *(void **)(a + 0x34);
    s32 cnt = *(s32 *)(a + 0x1C);
    u32 b24 = *(u32 *)(b + 0x24);
    u32 b18 = *(u32 *)(b + 0x18);
    s32 i;
    float t;
    u32 ti;

    if (p34 != 0) {
        for (i = 0; i < cnt; i++) {
            func_0018F038((void *)(p28 + (i << 4)), (void *)(p24 + (i << 4)), *(void **)(a + 0x34));
        }
    } else if (cnt > 0) {
        u32 src = p24;
        u32 dst = p28;
        i = cnt;
        do {
            VU0_LQC2(31, 0, src);
            VU0_SQC2(31, 0, dst);
            src += 16;
            dst += 16;
            i--;
            VU0_OP("nop");
        } while (i != 0);
    }

    {
        register float prev __asm__("$f1") = *(float *)(a + 0x30);
        register float denom __asm__("$f0");
        register float b0 __asm__("$f2");
        i = 0;
        denom = *(float *)(b + 8) - prev;
        b0 = *(float *)b;
        __asm__("" : "+f"(denom) : "f"(prev), "f"(b0));
        prev = b0 - prev;
        prev = prev / denom;
        MIPS_MFC1(ti, prev);
        *(float *)(a + 0x30) = b0;
    }

    if (cnt > 0) {
        do {
            s32 idx = (*(s32 **)(a + 0x20))[i];
            u32 v1 = (i * 16) + p28;
            u32 v0 = (i * 16) + p2C;
            u32 dst18;
            WindVec *dst24;
            float z;

            VU0_LQC2(31, 0, v1);
            VU0_LQC2(30, 0, v0);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, &tmp0);

            VU0_LQC2(31, 0, &tmp0);
            VU0_QMTC2_NI(30, ti);
            VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
            VU0_SQC2(31, 0, &tmp1);

            VU0_LQC2(31, 0, v0);
            VU0_LQC2(30, 0, &tmp1);
            VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, v0);

            dst18 = (idx << 4) + b18;
            VU0_LQC2(31, 0, v0);
            VU0_SQC2(31, 0, dst18);

            dst24 = (WindVec *)((idx << 4) + b24);
            z = 0.0f;
            dst24->w = z;
            dst24->z = z;
            dst24->y = z;
            dst24->x = z;
            i++;
        } while (i < cnt);
    }
}

void *rcfxWindNew(void) {
    void *p = _rcAlloc(0x60, D_0056DE50, 0x15);

    func_001A52B0(p);
    return p;
}

void func_001A52A8(void *p) {
    func_0018FC10(p);
}

void func_001A52B0(void *p) {
    R2Obj1A52 *o = p;

    o->w0 = 0x30006;
    o->p4 = (u8 *)rcfxWindNew + 0x40; /* DEBT(CAST) */
    o->w8 = 0;
    o->wC = 0;
    o->w10 = 0;
    o->p14 = (u8 *)rcfxWindCalc + 0x20; /* DEBT(CAST) */
    o->w18 = 0;
    o->f20 = 1.0f;
    o->f24 = 0.0f;
    o->w28 = 0;
    o->w2C = 0;
    o->w30 = 0;
    o->w34 = 0;
    o->f38 = 0.1f;
    o->w3C = 0;
    o->f40 = 1.0f;
    o->f48 = o->f24;
    o->f44 = o->f24;
    o->f50 = o->f24;
    o->f4C = o->f24;
}

void rcfxWindCalc(void *p, const Vec4 *direction, const Vec4 *variation, float strength)
{
    R2Obj1A52 *wind = p;
    register float *dst __asm__("$2") = &wind->f20; /* DEBT(REG): dst in $2 holds the target vector address held across the wind calculation. */
    register u32 *spread __asm__("$3"); /* DEBT(REG): spread in $3 holds the target vector address held across the wind calculation. */

    __asm__ volatile("" : "+r"(dst)); /* DEBT(ORDER): Keep dst live here before VU0_LQC2. */
    VU0_LQC2(31, 0, direction);
    VU0_SQC2(31, 0, dst);
    spread = (u32 *)&wind->w30;
    __asm__ volatile("" : "+r"(spread)); /* DEBT(ORDER): Keep spread live here before VU0_LQC2. */
    VU0_LQC2(31, 0, variation);
    VU0_SQC2(31, 0, spread);
    wind->f40 = strength;
}

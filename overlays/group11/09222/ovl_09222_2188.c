/* PAL 0x01B02188, container 09222 (1,016 B). */
#include "common.h"

#include "ovl_resident.h"
typedef int int128 __attribute__((mode(TI)));

#include "../../types/Param.h"
#include "externs.h"

extern void *D_01B00410_c;
extern u8 D_01B007F8_b[];
extern u8 D_01B007F8_d[];
extern u8 D_01B007F8_e[];
extern u8 D_01B007F8_i[];
extern u8 D_01B009B0[];
extern u8 D_01B00A80[];
extern u8 D_01B00E18[];

extern float func_00110180(void *);

extern void func_01B082E0(void *);
extern void func_01B09C10(void *);
extern void func_01B0C360(void *);
extern void func_01B0E2E0(void *);
extern void func_01B0E6E8(void *);

void func_01B02188(u8 *s1)
{
    register void *r2_4_1 __asm__("$4");
    register u32 r_2_1 __asm__("$2");
    register u32 r_5_1 __asm__("$5");
    register u32 r_3_1 __asm__("$3");
    union {
        float v0[4];
        struct {
            u32 pad[4];
            Param u10;
        } s10;
        struct {
            u32 pad[8];
            Param u20;
        } s20;
    } u;
    Param *p = &u.s10.u10;
    u8 *d5d0;
    u8 *d818;
    u8 *de18;
    u8 *d540;
    float fval;
    float f20;
    u8 *part_ptr = s1 + 0x100;
    u8 *p160;
    u8 *p2f0;
    register u8 *p320 __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *p130;
    u8 *p350;
    void *res;
    u8 *volatile effect;
    u8 *volatile p550; /* DEBT(FAKE): volatile keeps local pointer on stack */
    u8 *volatile p2b0; /* DEBT(FAKE): volatile keeps local pointer on stack */

    {
        r2_4_1 = p;
        p160 = s1 + 0x160;
        p2f0 = s1 + 0x2F0;
        p320 = s1 + 0x320;
        p130 = s1 + 0x130;
        p350 = s1 + 0x350;
        __asm__("" : "+r"(r2_4_1) : "r"(p160), "r"(p2f0), "r"(p320), "r"(p130), "r"(p350) : "lo");
        p->p[1] = D_01B007F8;
        u.s10.u10.p[0] = part_ptr;
        func_01B06D88(r2_4_1);
    }

    {
        float f0;
        u32 ha1;
        float f1;
        void *a0p;
        void *a1p;
        float *a2p;
        f20 = 1.0f;
        f0 = -7.5f;
        ha1 = 0x01B00000;
        f1 = -10.0f;
        a0p = s1 + 0x120;
        u.v0[3] = f20;
        __asm__("" : "+r"(ha1) : "f"(f0), "f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a1p = (void *)(ha1 + 0x09B0);
        __asm__("" :  : "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.v0[1] = f0;
        a2p = u.v0;
        u.v0[2] = f1;
        u.v0[0] = 0.0f;
        func_002DCE08(a0p, a1p, a2p);
    }

    {
        r_3_1 = (u32)D_01B007F8_b;
        u.s10.u10.p[0] = p130;
        p->p[1] = (void *)r_3_1;
        func_01B06D88(p);
    }

    {
        void *v1;
        Param *v0;
        float f0;
        u32 hs2;
        u.s20.u20.p[0] = p160;
        r_5_1 = (u32)(s1 + 0x3B0);
        *(float *)(s1 + 0x150) = f20;
        r_3_1 = 0x01B00000;
        __asm__("");
        effect = (u8 *)r_5_1;
        v0 = &u.s20.u20;
        *(float *)(s1 + 0x154) = f20;
        r_5_1 = (u32)(s1 + 0x550);
        f0 = 0.6f;
        __asm__("" : "+r"(r_3_1) :  : "memory");
        v1 = (void *)(r_3_1 + 0x0880);
        __asm__("");
        p550 = (u8 *)r_5_1;
        hs2 = 0x01B00000;
        *(float *)(s1 + 0x158) = f20;
        r_5_1 = (u32)(s1 + 0x2B0);
        __asm__("" : "+r"(hs2), "+r"(v0) :  : "memory");
        *(float *)(s1 + 0x15C) = f0;
        d5d0 = (u8 *)(hs2 + 0x05D0);
        u.s20.u20.p[3] = part_ptr;
        {
            Param *a0m = v0;
            p2b0 = (u8 *)r_5_1;
            v0->p[4] = v1;
            __asm__ volatile("" : "+r"(v0));
            r_3_1 = (u32)(D_01B009B0 - 0x1B8);
            u.s20.u20.p[5] = p130;
            v0->p[2] = d5d0;
            v0->p[1] = (void *)r_3_1;
            func_01B0AAA8(a0m);
        }
    }

    d818 = D_01B00818;
    u.s10.u10.p[3] = D_01B0F6FC;
    p->p[4] = D_01B0F6D0;
    p->w[5] = 1;
    u.s10.u10.p[0] = s1;
    p->p[1] = d818;
    u.s10.u10.p[2] = p160;
    func_01B0D330(p);

    {
        r_5_1 = (u32)D_01B007F8_d;
        u.s10.u10.p[0] = p2f0;
        p->p[1] = (void *)r_5_1;
        func_01B06D88(p);
    }

    {
        int128 q = *(int128 *)(s1 + 0x120);
        Param *a0m;
        a0m = p;
        u.s10.u10.p[0] = p320;
        *(int128 *)(s1 + 0x310) = q;
        __asm__ volatile("" : "+r"(a0m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p[1] = D_01B007F8_e;
        func_01B06D88(a0m);
    }

    {
        float f0 = 0.002f;
        u32 hv1;
        Param *a0m;
        hv1 = 0x01B00000;
        *(float *)(s1 + 0x348) = f20;
        __asm__ volatile("" : "+r"(hv1));
        r_3_1 = hv1 + 0x07F8;
        *(float *)(s1 + 0x340) = f20;
        a0m = p;
        __asm__ volatile("" : "+r"(a0m));
        *(float *)(s1 + 0x344) = f20;
        *(float *)(s1 + 0x34C) = f0;
        u.s10.u10.p[0] = p350;
        __asm__("" : "+r"(r_3_1) :  : "memory");
        p->p[1] = (void *)r_3_1;
        func_01B08DF0(a0m);
    }

    *(unsigned long *)(s1 + 0x370) = 0;
    *(unsigned long *)(s1 + 0x378) = 0;

    {
        u.s10.u10.p[1] = p350;
        r_2_1 = (u32)(s1 + 0x380);
        u.s10.u10.p[0] = (void *)r_2_1;
        func_01B09C10(p);
    }

    {
        u8 *a0e = effect;
        s32 v0c;
        s32 v1c;
        void *a1d;
        Param *a0m;
        v0c = 0x2000;
        v1c = 0x1000;
        r_5_1 = 0x01B00000;
        __asm__ volatile("" : "+r"(v0c), "+r"(r_5_1) : "r"(v1c));
        u.s10.u10.p[0] = a0e;
        a1d = (void *)(r_5_1 + 0x07F8);
        p->p[2] = d5d0;
        a0m = p;
        *(unsigned long *)(s1 + 0x3A8) = 0;
        __asm__("" : "+r"(a1d) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(s32 *)(s1 + 0x3A0) = v0c;
        *(s32 *)(s1 + 0x3A4) = v1c;
        u.s10.u10.p[4] = p350;
        u.s10.u10.p[5] = p320;
        __asm__ volatile("" : "+r"(a0m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p[1] = a1d;
        u.s10.u10.p[3] = p2f0;
        func_01B0AAA8(a0m);
    }

    func_002DD0B0(p550, D_01B00A80);

    fval = func_00110180(func_001B4E58(D_01B00428));

    {
        u8 *v0p = s1 + 0x500;
        float f2 = 0.63f;
        Param *a0m;
        float f1;
        __asm__("" :  : "f"(f2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[0] = v0p;
        r_3_1 = (u32)(s1 + 0x824);
        v0p = p550;
        a0m = p;
        f1 = 3.0f;
        u.s10.u10.p[1] = p2f0;
        u.s10.u10.f[3] = fval;
        u.s10.u10.p[2] = v0p;
        p->f[4] = f2;
        p->f[6] = f1;
        u.s10.u10.p[7] = (void *)r_3_1;
        u.s10.u10.w[5] = 0;
        func_01B082E0(a0m);
    }

    {
        float f0 = 0.5f;
        void *a0p;
        s32 a1v;
        s32 a2v;
        r_3_1 = 0x01B00000;
        __asm__("" :  : "r"(r_3_1));
        a0p = *(void **)(r_3_1 + 0x0410);
        *(float *)(s1 + 0x530) = f0;
        a1v = 4;
        *(float *)(s1 + 0x534) = f0;
        a2v = 0;
        res = func_002B49A0(a0p, a1v, a2v);
    }

    {
        u8 *a1e;
        p->p[1] = d818;
        r_3_1 = (u32)(s1 + 0x2C8);
        r2_4_1 = p;
        u.s10.u10.p[0] = (void *)r_3_1;
        __asm__("" : "+r"(r2_4_1), "+r"(r_3_1));
        a1e = effect;
        u.s10.u10.p[3] = res;
        u.s10.u10.p[2] = a1e;
        func_01B0C360(r2_4_1);
    }

    {
        r_3_1 = (u32)p2b0;
        r_2_1 = 0x01B00000;
        __asm__ volatile("" : "+r"(r_2_1));
        u.s10.u10.p[2] = s1;
        r_2_1 = r_2_1 + 0x1F00;
        u.s10.u10.p[0] = (void *)r_3_1;
        p->p[1] = (void *)r_2_1;
        func_01B0E2E0(p);
    }

    {
        r2_4_1 = p2b0;
        r_2_1 = (u32)D_01B007E0;
        u.s10.u10.p[1] = r2_4_1;
        u.s10.u10.p[0] = (void *)r_2_1;
        func_01B0E6E8(p);
    }

    {
        void *v1p;
        void *v0p;
        Param *a0m;
        register u8 *dde0_r __asm__("$21");
        r_5_1 = 0x01B00000;
        r_2_1 = 0x01B00000;
        __asm__ volatile("" : "+r"(r_2_1));
        v1p = *(void **)(r_5_1 + 0x0410);
        v0p = (void *)(r_2_1 + 0x0B20);
        p->p[2] = v0p;
        de18 = D_01B00E18;
        *(s16 *)(s1 + 0x560) = 0;
        __asm__("");
        d540 = D_01B00540;
        r_2_1 = (u32)(D_01B00B20 - 0x328);
        u.s10.u10.p[0] = de18;
        u.s10.u10.p[4] = v1p;
        p->p[3] = d540;
        a0m = p;
        p->p[1] = (void *)r_2_1;
        dde0_r = de18 - 0x38;
        u.s10.u10.w[5] = 0;
        func_01B0CAC0(a0m);

        u.s10.u10.p[0] = de18;
        u.s10.u10.w[1] = 0;
        func_01B0CA88(p);

        {
            r_2_1 = (u32)D_01B00410_c;
            r2_4_1 = D_01B007F8_i;
            p->p[1] = r2_4_1;
            u.s10.u10.p[2] = p160;
            p->p[3] = d540;
            u.s10.u10.p[4] = (void *)r_2_1;
            p->w[5] = 2;
            u.s10.u10.p[0] = dde0_r;
            func_01B0CAC0(p);
        }

        u.s10.u10.p[0] = dde0_r;
        u.s10.u10.w[1] = 0;
        func_01B0CA88(p);
    }

    *(s32 *)(s1 + 0x820) = 0;
}

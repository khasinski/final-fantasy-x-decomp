/* PAL 0x01B09828, container 09217. Antigravity effect dispatcher. */
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;
    float f1C;
    float f20;
    float f24;
    u32 pad28;
    s32 timer;
} OvlObj9828;

typedef struct {
    void *w00;
    OvlObj9828 *obj;
} OvlCtx9828;

typedef struct {
    u8 pad00[0x20];
    u8 items[8][0xA0];
    s32 count;
} List7B20;

typedef struct {
    u8 pad00[0x20];
    float f20, f24, f28, f2C;
} VecObj9828;

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
} Node7A30;

typedef struct {
    u8 pad00[3];
    u8 b03;
    u8 pad04[3];
    u8 b07;
    u8 pad08[0x1C];
    float f24;
} Data6A0;

extern void *D_01B00690;
extern u32 D_01B006F4;
extern u32 D_01B006F8;
extern u8 D_01B008B0[];
extern u8 D_01B00AD8[];
extern u8 D_01B00AF8[];
extern u8 D_01B07910[];
extern List7B20 D_01B07B20;
extern u8 D_01B08060[];
extern u8 D_01B080A0[];
extern u8 D_01B08190[];
extern u8 D_01B081E0[];
extern u8 D_01B08240[];
extern u8 D_01B082D0[];
extern u8 D_01B086C0[];
extern u8 D_01B08AB0[];
extern u8 D_01B090B0[];
extern u8 D_01B15B78[];
extern void *D_01B15BA4;

struct Chr;
extern void *MsGetChrHandle(int arg);
extern s32 MsEffectCheckMotion(u32);
extern void MsEffectEndMotion(u32, s32);

extern void func_01B0A318(void *);
extern void func_01B0A550(void *);
extern void func_01B0A598(void *);
extern void func_01B0A908(void *);
extern void func_01B0EC58(void *);
extern void func_01B0F128(void *);
extern void func_01B0FB98(void *);
extern void func_01B10700(void *);
extern void func_01B11668(void *);
extern void func_01B12F20(void *);
extern void func_01B12F58(void *);
extern void func_01B137C8(void *);
extern void func_01B14820(void *);

typedef union {
    void *p;
    u8 *b;
    u32 u;
    s32 s;
} Slot9828;

typedef struct {
    void *w0;
    void *w1;
    u32 w2;
    u32 w3;
    u8 b16;
} InitMsg9828;

static __inline__ void call_14820(void *p) { void *m = p; func_01B14820(&m); }

void ovl_09217_9828(OvlCtx9828 *ctx)
{
    register Slot9828 ha0 __asm__("$4"); /* DEBT(REG): keep $a0 for split base/loop-bound/flag temps across case 20/21 */
    register Slot9828 ha1 __asm__("$5"); /* DEBT(REG): keep $a1 for split base/flag temps across case 20/21 */
    register Slot9828 hv1_a __asm__("$3"); /* DEBT(REG): keep $v1 for split 0x01B00000 bases across case 20/21 */
    register Slot9828 k160 __asm__("$2"); /* DEBT(REG): keep $v0 for stride 0xA0 and split bases in case 20/21 */
    OvlObj9828 *obj = ctx->obj;
    union {
        Slot9828 w[16];
        InitMsg9828 init;
        struct {
            Slot9828 m0[4];
            Slot9828 m1[4];
            void *m2[6];
        } s;
    } msg;
    s32 i;

    switch (obj->state) {
    case 0:
        msg.init.w0 = &D_01B07B20;
        msg.init.w1 = D_01B00AD8;
        msg.init.w2 = D_01B006F4;
        msg.init.w3 = 0;
        msg.init.b16 = 1;
        func_01B0A908(&msg);
        obj->state = 10;
        /* fall through */

    case 10:
        MsEffectSetMotion(D_01B006F8, 0xC2);
        obj->timer = 0;
        obj->state++;
        /* fall through */

    case 11: {
        u8 *p82d0;
        u8 *p81e0;
        u8 *p8ab0;
        u8 *p8190;
        u8 *p8060;
        if (obj->timer < 5) {
            break;
        }
        p82d0 = D_01B082D0;
        p81e0 = D_01B081E0;
        p8ab0 = D_01B08AB0;
        p8190 = D_01B08190;
        p8060 = D_01B08060;
        msg.w[2].p = MsGetChrHandle(D_01B006F8);
        msg.w[3].u = 0x16;
        msg.w[0].p = p8190;
        msg.w[1].p = D_01B00AD8;
        func_01B0FB98(&msg);

        *(float *)(p8190 + 0x38) = -1.0f;
        msg.w[0].p = p8060;
        msg.w[1].p = D_01B00AD8;
        func_01B10700(&msg);

        p8060[0x34] = *(u8 *)&D_01B006F8;
        msg.w[0].p = p81e0;
        msg.w[1].p = D_01B00AD8;
        func_01B0EC58(&msg);

        ((VecObj9828 *)p81e0)->f20 = 1.0f;
        ((VecObj9828 *)p81e0)->f24 = 1.0f;
        ((VecObj9828 *)p81e0)->f28 = 1.0f;
        ((VecObj9828 *)p81e0)->f2C = 0.3f;

        msg.w[0].p = p82d0;
        msg.w[1].p = D_01B00AD8;
        msg.w[2].p = D_01B008B0;
        msg.w[3].p = p8190;
        msg.w[4].p = p8060;
        msg.w[5].p = p81e0;
        func_01B11668(&msg);

        p82d0[0x14C] = 1;
        msg.w[0].p = p8ab0;
        msg.w[1].p = D_01B00AF8;
        msg.w[2].p = p82d0;
        msg.w[3].p = D_01B15BA4;
        msg.w[4].p = D_01B15B78;
        msg.w[5].u = 0;
        func_01B137C8(&msg);

        msg.w[0].p = D_01B090B0;
        msg.w[1].p = D_01B00AD8;
        msg.w[2].p = D_01B008B0;
        msg.w[3].p = p8190;
        msg.w[4].p = D_01B00690;
        msg.w[5].u = 0;
        func_01B12F58(&msg);

        msg.w[0].p = D_01B090B0;
        msg.w[1].u = 0;
        func_01B12F20(&msg);

        obj->timer = 0;
        obj->state = 20;
        break;
    }

    case 20: {
        u8 *p0b20;
        u8 *p7910;
        u8 *p7a30;
        u8 *p80a0;
        List7B20 *list;
        register s32 j __asm__("$17"); /* DEBT(REG): keep loop counter in $s1 over p7a30 ($s2) / p7910 ($s3) */
        if (obj->timer < 20) {
            break;
        }
        {
            u8 *hv0 = (u8 *)0x01B00000;
            register u8 *ha2 __asm__("$6") = (u8 *)0x01B00000; /* DEBT(REG): keep D_01B07910 high half in $a2 */
            u8 *hv1;
            ha1.b = (u8 *)0x01B00000;
            ha0.b = (u8 *)0x01B10000;
            __asm__ volatile("" : "+r"(hv0), "+r"(ha2), "+r"(ha1.b), "+r"(ha0.b)); /* DEBT(ORDER): keep 4 lui bases before addiu s6,v0,2848 */
            p0b20 = hv0 + 0x0B20;
            hv1 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): keep lui v1 before addiu s3/s2/s4/s5 */
            p7910 = ha2 + 0x7910;
            p7a30 = ha1.b + 0x7A30;
            p80a0 = ha0.b - 0x7F60;
            list = (List7B20 *)(hv1 + 0x7B20);
        }
        KeThResHd_Init(p0b20, 6, 0x60);
        j = 0;
        {
            if (list->count > 0) {
                do {
                    {
                        u32 v1m;
                        u8 *v0m;
                        k160.u = 0xA0;
                        v1m = k160.u * j;
                        v0m = ((List7B20 *)((u8 *)list + v1m))->items[0];
                        j++;
                        msg.w[0].p = p80a0;
                        msg.w[1].p = D_01B00AD8;
                        msg.w[2].p = v0m;
                        func_01B0F128(&msg);
                    }

                    msg.w[0].p = p7a30;
                    p80a0[0x44] = 3;
                    msg.w[2].p = p80a0;
                    msg.w[1].p = D_01B00AD8;
                    p80a0 += 0x50;
                    msg.w[3].u = 0;
                    func_01B0A318(&msg);

                    {
                        float f2 = 15.0f;
                        u32 hv0_a = 0x01B10000;
                        float f0 = 1.0f;
                        register float f1 __asm__("$f1"); /* DEBT(REG): keep 6.0f in $f1 (local-alloc assigns $f0 due to shorter live range than f0) */
                        u32 hv1;
                        u32 v1_6a0;
                        u32 v0_8060;
                        __asm__("" : "+r"(hv0_a) : "f"(f2)); /* DEBT(ORDER): keep lui v0,0x1b1 after 15.0f mtc1 */
                        k160.u = hv0_a - 0x7E70;
                        f1 = 6.0f;
                        hv1 = 0x01B00000;
                        __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): keep lui v1,0x1b0 before swc1 f2,48(s2) and addiu 1696 after */
                        ((Node7A30 *)p7a30)->f30 = f2;
                        v1_6a0 = hv1 + 0x06A0;
                        ((Node7A30 *)p7a30)->f34 = f0;
                        ha0.p = &msg;
                        ((Node7A30 *)p7a30)->f38 = f1;
                        msg.w[3].u = k160.u;
                        k160.u = 0x01B10000;
                        __asm__("" : "+r"(k160.u)); /* DEBT(ORDER): keep lui v0,0x1b1 before sw s3,0(sp) and addiu -32672 after */
                        v0_8060 = k160.u - 0x7FA0;
                        msg.w[0].p = p7910;
                        __asm__ volatile("" : "+f"(f0), "+f"(f1)); /* DEBT(ORDER): keep f0/f1 ref counts above f2 so f2 allocates $f2 */
                        msg.w[2].p = p7a30;
                        msg.w[1].p = D_01B00AD8;
                        p7a30 += 0x50;
                        msg.w[4].p = p0b20;
                        __asm__(""); /* DEBT(ORDER): keep sw s6,16(sp) before sw v1,20(sp) and delay-slot sw v0,24(sp) */
                        msg.w[5].u = v1_6a0;
                        msg.w[6].u = v0_8060;
                        func_01B0A598(ha0.p);
                    }

                    {
                        ha0.s = list->count;
                        p7910[0x34] |= 0x10;
                        p7910[0x54] |= 0x01;
                        p7910 += 0x60;
                        if (j >= ha0.s) {
                            break;
                        }
                    }
                } while (1);
                hv1_a.b = (u8 *)0x01B00000;
            } else {
                hv1_a.b = (u8 *)0x01B00000;
            }

            {
                void *d690;
                void *ad8;
                u8 *p90e8;
                ha0.b = (u8 *)0x01B10000;
                __asm__("" : "+r"(ha0.b)); /* DEBT(ORDER): keep lui a0,0x1b1 before lw a2,1680(v1) */
                d690 = *(void **)(hv1_a.b + 0x0690);
                ad8 = D_01B00AD8;
                p90e8 = ha0.b - 0x6F18;
                msg.w[1].p = ad8;
                {
                    u32 hv0_2 = 0x01B10000;
                    u32 v0_8190;
                    void *a0p;
                    hv1_a.p = D_01B008B0;
                    ha1.u = 1;
                    __asm__ volatile("" : "+r"(hv0_2)); /* DEBT(ORDER): keep lui v0,0x1b1 before addiu v1/li a1 and addiu v0,-32368 after */
                    v0_8190 = hv0_2 - 0x7E70;
                    msg.w[2].p = hv1_a.p;
                    a0p = &msg;
                    msg.w[3].u = v0_8190;
                    msg.w[4].p = d690;
                    __asm__("" : "+r"(ha1.u)); /* DEBT(ORDER): keep sw a1,20(sp) after sw a2,16(sp) */
                    msg.w[5].u = ha1.u;
                    msg.w[0].p = p90e8;
                    func_01B12F58(a0p);
                }

                msg.w[0].p = p90e8;
                msg.w[1].u = 0;
                func_01B12F20(&msg);
            }
        }

        obj->timer = 0;
        obj->state++;
        break;
    }

    case 21: {
        s32 cnt;
        u8 *p6f0;
        s32 j;
        if (obj->timer >= 15) {
            obj->state = 30;
            break;
        }
        {
            u8 *hv1 = (u8 *)0x01B00000;
            List7B20 *l0;
            k160.b = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(hv1), "+r"(k160.b)); /* DEBT(ORDER): keep lui v1/v0 before addiu 31520/1776 (prevent D_01B07B20+1312 folding) */
            l0 = (List7B20 *)(hv1 + 0x7B20);
            p6f0 = k160.b + 0x06F0;
            cnt = l0->count;
        }
        j = 0;
        if (cnt > 0) {
            float f20;
            u8 *p8db0;
            Slot9828 *p1;
            register void **p2 __asm__("$21"); /* DEBT(REG): keep msg.s.m2 in $s5 over s3/s4/s6 */
            ha1.b = (u8 *)0x01B10000;
            f20 = 1.0f;
            __asm__("" : "+r"(ha1.b)); /* DEBT(ORDER): keep lui a1,0x1b1 before 1.0f mtc1 and addiu s8,-29264 after */
            p8db0 = ha1.b - 0x7250;
            __asm__("" :  : "r"(j)); /* DEBT(ORDER): keep move s4,zero in blez delay slot before p1/p2 setup */
            p1 = msg.s.m1;
            p2 = msg.s.m2;
            do {
                if (*p6f0 == 0) {
                    msg.w[0].p = D_01B07910 + j * 0x60;
                    func_01B0A550(&msg);
                    if (msg.w[1].u != 0) {
                        u8 *s1_tmp;
                        u8 *s0 = D_01B08240 + j * 0x30;
                        u8 *s1 = s1_tmp = D_01B086C0 + j * 0x150;
                        u8 *s2 = D_01B080A0 + j * 0x50;
                        {
                            void *tmp = D_01B00AD8;
                            p1[1].p = tmp;
                        }
                        msg.s.m1[0].p = s0;
                        func_01B0EC58(p1);

                        {
                            float f0 = 1.3f;
                            u8 *hv0;
                            void *a0p;
                            hv1_a.b = (u8 *)0x01B00000;
                            __asm__("" : "+f"(f0), "+r"(hv1_a.b)); /* DEBT(ORDER): keep lui v1 after 1.3f mtc1 and before sw s1,32(sp) */
                            msg.s.m2[0] = s1;
                            hv1_a.b = hv1_a.b + 0x0AD8;
                            __asm__(""); /* DEBT(ORDER): keep addiu v1,2776 before swc1 f0,44(s0) */
                            ((VecObj9828 *)s0)->f2C = f0;
                            hv0 = (u8 *)0x01B00000;
                            __asm__ volatile("" : "+r"(hv0)); /* DEBT(ORDER): keep lui v0 before sw s0,52(sp) and addiu v0,2224 after */
                            msg.s.m2[5] = s0;
                            k160.b = hv0 + 0x08B0;
                            p2[1] = hv1_a.b;
                            a0p = p2;
                            ((VecObj9828 *)s0)->f20 = f20;
                            hv1_a.b = (u8 *)0x01B00000;
                            ((VecObj9828 *)s0)->f24 = f20;
                            __asm__ volatile("" : "+r"(a0p), "+r"(hv1_a.b)); /* DEBT(ORDER): keep lui v1 before swc1 f20,36(s0) and addiu 2176 after */
                            hv1_a.b = hv1_a.b + 0x0880;
                            ((VecObj9828 *)s0)->f28 = f20;
                            p2[2] = k160.b;
                            __asm__("" :  : "m"(s1[0x14C])); /* DEBT(ORDER): keep swc1 f20,40(s0) and sw v0,8(s5) before sw s2,44(sp) */
                            msg.s.m2[3] = s2;
                            p2[4] = hv1_a.b;
                            func_01B11668(a0p);
                        }

                        {
                            void *d5ba4 = D_01B15BA4;
                            void *a0p;
                            void *v1_5b78;
                            u32 k1_b;
                            hv1_a.u = 1;
                            a0p = p1;
                            s1[0x14C] = (u8)hv1_a.u;
                            __asm__("" : "+r"(a0p) : "r"(d5ba4), "m"(s1[0x14C])); /* DEBT(ORDER): keep lw a1,D_01B15BA4 and sb v1,332(s1) before msg stores */
                            msg.s.m1[2].p = s1;
                            k160.p = D_01B00AF8;
                            __asm__(""); /* DEBT(ORDER): keep lui/addiu D_01B00AF8 before sw a1,28(sp) */
                            msg.s.m1[3].p = d5ba4;
                            msg.s.m1[0].p = p8db0;
                            v1_5b78 = D_01B15B78;
                            p1[1].p = k160.p;
                            k1_b = 1;
                            __asm__("" : "+r"(v1_5b78), "+r"(k1_b) : "m"(p1[1])); /* DEBT(ORDER): keep sw v0,4(s3) before li v0,1 and delay-slot sw v0,20(s3) */
                            p1[4].p = v1_5b78;
                            p1[5].u = k1_b;
                            func_01B137C8(a0p);
                        }

                        MsSetDamage(D_01B006F4, *(u32 *)(*(u8 **)(s2 + 0x3C) + 0x54), 0);
                        {
                            List7B20 *l1;
                            ha0.u = 1;
                            k160.b = (u8 *)0x01B00000;
                            __asm__("" : "+r"(k160.b)); /* DEBT(ORDER): keep lui v0,0x1b0 before sb a0,0(s6) and avoid extern lo_sum temp reg */
                            *p6f0 = (u8)ha0.u;
                            l1 = (List7B20 *)(k160.b + 0x7B20);
                            cnt = l1->count;
                        }
                    } else {
                        List7B20 *l2;
                        hv1_a.b = (u8 *)0x01B00000;
                        __asm__("" : "+r"(hv1_a.b)); /* DEBT(ORDER): avoid extern lo_sum temp reg and prevent tail-merge with if-branch */
                        l2 = (List7B20 *)(hv1_a.b + 0x7B20);
                        cnt = l2->count;
                    }
                }
                p6f0++;
                p8db0 += 0x100;
            } while (++j < cnt);
        }
        {
            u8 *hv0 = (u8 *)0x01B00000;
            Data6A0 *p6a0;
            __asm__("" : "+r"(hv0)); /* DEBT(ORDER): keep lui v0 before 0.8f mtc1 and coalesce addiu v0,v0,1696 */
            p6a0 = (Data6A0 *)(hv0 + 0x06A0);
            if (p6a0->f24 < 0.8f) {
                float v = p6a0->f24 * 1.2f;
                p6a0->f24 = v;
                if (v > 0.8f) {
                    p6a0->f24 = 0.8f;
                }
            }
        }
        break;
    }

    case 30: {
        u8 *ha1 = (u8 *)0x01B00000;
        float f1 = 1.0f;
        Data6A0 *p6a0;
        s32 st31;
        __asm__ volatile("" : "+r"(ha1) : "f"(f1)); /* DEBT(ORDER): keep lui a1,0x1b0 before 1.0f mtc1 so case 30/31 share section base */
        p6a0 = (Data6A0 *)(ha1 + 0x06A0);
        st31 = 31;
        obj->f1C = (float)p6a0->b03;
        obj->f20 = (float)p6a0->b07;
        obj->f24 = f1;
        obj->state = st31;
        goto case31_body; /* DEBT(GOTO): share section base lui a1,0x1b0 across case 30/31 fallthrough */

    case 31:
        ha1 = (u8 *)0x01B00000;
    case31_body: {
        Data6A0 *p6a0_31;
        __asm__("" : "+r"(ha1)); /* DEBT(ORDER): keep addiu v1,a1,1696 in bc1t delay slot */
        p6a0_31 = (Data6A0 *)(ha1 + 0x06A0);
        if (obj->f24 != 0.0f) {
            obj->f24 -= 0.15f;
            if (obj->f24 < 0.0f) {
                obj->f24 = 0.0f;
            }
            p6a0_31->b03 = (s32)(obj->f1C * obj->f24);
            p6a0_31->b07 = (s32)(obj->f20 * obj->f24);
        } else {
            obj->state = 10000;
        }
        break;
    }
    }

    case 10000:
        if (MsEffectCheckMotion(D_01B006F8) != 0) {
            MsEffectEndMotion(D_01B006F8, 0);
            call_14820(ctx->w00);
        }
        break;
    }

    obj->timer++;
}

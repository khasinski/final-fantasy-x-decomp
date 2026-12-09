/* tu_169 0x19fc00-0x1a21e0: low; ~rcef (config/tu_map.tsv) */
#define func_001A1A68 _hdr_func_001A1A68
#define func_001A1BE8 _hdr_func_001A1BE8
#define Sg_Blur _hdr_Sg_Blur
#define MsGetEff2Chr _hdr_MsGetEff2Chr
#include "common.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/r2.h"
#include "ffx/w3.h"
#include "ffx/u2.h"
#include "vu0.h"
#undef MsGetEff2Chr
#undef func_001A1A68
#undef func_001A1BE8
#undef Sg_Blur

void Sg_Blur(int);
void pppInitEnv(void *, int, int, int);
int MsGetEff2Chr(int);

typedef struct RcefMainCtx {
    s32 w00;
    s32 w04;
    s32 w08;
    u8 *p0C;
    HeapMgr *w10;
    s32 w14;
    void **w18;
    W3Sched sched;
    s32 w198;
    s32 w19C;
    s32 w1A0[22];
    u8 b1F8;
    u8 pad1F9[7];
    s32 w200;
    s32 w204;
    float f208;
    s32 w20C;
    s32 w210;
    s32 w214;
    s32 w218;
    float f21C;
    s32 w220;
    s32 w224;
    s32 w228;
    s32 w22C;
    s32 w230;
    s32 w234;
    s32 w238;
} RcefMainCtx;

void func_0019FC00(RcefMainCtx *o, int a1, u8 *a2, int a3, int t0, u8 *t1, int t2, int *t3, HeapMgr *env)
{
    int i;

    pppInitEnv(env, 0, a3, t0);
    D_006A3924 = env;
    o->w00 = 0;
    o->w04 = a1;
    o->w08 = (s32)(a2 + 0x10); /* DEBT(CAST): pointer stored in s32 field */
    o->p0C = t1;
    o->w10 = env;
    o->w14 = t2;
    o->w18 = (void **)pppMemAlloc(env, env->sub, t2 * 4);
    func_001A1ED8(&o->sched);
    if (rcefIsBattle() != 0) {
        s8 *list;

        o->w198 = MsGetEff2Chr(a1);
        list = (s8 *)MsGetTargetSortList(a1, &o->w19C, 0);
        for (i = 0; i < o->w19C; i++) {
            o->w1A0[i] = list[i];
        }
    }
    o->w238 = 0;
    o->b1F8 = 0x44;
    for (i = 0; i < t2; i++) {
        u32 *d;

        op_oef2_set2(o->w08);
        d = (u32 *)op_oef2_a_get(o->w08, 8, i);
        o->w18[i] = d;
        o->w10->res = (struct T6_LtRes *)d[5]; /* DEBT(CAST): untyped header fields */
        o->w10->tbl = (DataRef **)d[6];
        o->w10->grp = (struct T6_LtGrp *)d[7];
        _pppInitData(d, t3[i]);
    }
    if (FFXIsDebug() != 0 && FFXIsPC() != 0) {
        *(RcefMainCtx **)0x01B0003C = o;
    }
    func_002D02E8(o->w08, 0, 1000, 2048);
    op_oef2_sound_cue_multi(o->w08, 0, 1000, 2048);
}

void rcefMainProcRunAfter(void *p) {
    S2Obj1C *o = p;
    HeapMgr *temp_4;
    void *temp_6;

    temp_4 = o->w10;
    temp_6 = o->w18;
    D_006A3924 = temp_4;
    if (temp_6 != 0) {
        func_00267028(temp_4, temp_4->sub, temp_6);
        o->w18 = 0;
    }
    func_001A1F28(&o->sched);
}

void func_0019FE38(S2Obj1C *o)
{
    D_006A3924 = o->w10;
}

void func_0019FE48(S2Obj1C *o)
{
    D_006A3924 = o->w10;
}

/* RcefMainCtx defined above func_0019FC00 */

extern float D_006A3970[16];
extern float D_006A3A70[16];
extern float D_00313EF0[16];
void func_002DCF48(void *dst, void *src);
void MsEffectTerminate(int key);
void func_001A0308(void *ctx);
void func_001A08A8(RcefMainCtx *o);
void func_001A0A10(void *o);

void func_0019FE58(RcefMainCtx *o)
{
    W3Sched *sched = &o->sched;

    D_006A3924 = o->w10;
    func_001A9EE0(D_006A3970);
    func_001AACA0(D_006A3A70);
    func_002DD0C0(D_00313EF0, D_006A3970);
    D_00313EF0[12] = D_00313EF0[13] = D_00313EF0[14] = 0.0f;
    func_002DCF48(D_00313EF0, D_00313EF0);
    D_006A3BCC = o->p0C;
    rcefTaskCtrlProc(&sched->head);
    if (func_001A2040(sched) != 0) {
        MsEffectTerminate(o->w04);
    }
    if (o->w200 == 0) {
        func_001A0308(o);
    }
    func_001A08A8(o);
    func_001A0A10(o);
    o->w238++;
}

void *func_0019FF48(S2Obj1C *o) {
    void *p = rcefObjNew();

    rcefObjInit(p);
    func_001A1FF0(&o->sched.head, p);
    return p;
}

void *func_0019FF90(S2Obj1C *o, int fn) {
    void *p = func_0019FF48(o);

    func_001A1D08(p, fn);
    return p;
}

s32 _m2c_rcefMainKickPar_func_001A14D0(void *, void *, s32, void *, void *, void *) __asm__("func_001A14D0");
void rcefMainKickPar(S2Obj1C *arg0, S2Obj1A *arg1, s32 arg2, s32 arg3) {
    _m2c_rcefMainKickPar_func_001A14D0(arg1->b280, arg0->w18[arg2], arg3, arg1->m1F0, arg1->v160, arg1->v170);
}

int *_m2c_func_001A0000_op_oef2_a_get(int a, int b, int c) __asm__("op_oef2_a_get");
s32 _m2c_func_001A0000_func_001A1780(void *, s32 *, void *, void *) __asm__("func_001A1780");
void func_001A0000(S2Obj1C *arg0, S2Obj1A *arg1, s32 arg2) {
    _m2c_func_001A0000_func_001A1780(arg1->b330, _m2c_func_001A0000_op_oef2_a_get(arg0->w8, 4, arg2), arg1->m1F0, arg1->v170);
}

int *_m2c_func_001A0040_op_oef2_a_get(int a, int b, int c) __asm__("op_oef2_a_get");
s32 _m2c_func_001A0040_func_001A1A08(void *, s32 *, void *, void *) __asm__("func_001A1A08");
void func_001A0040(S2Obj1C *arg0, S2Obj1A *arg1, s32 arg2) {
    _m2c_func_001A0040_func_001A1A08(arg1->b3C0, _m2c_func_001A0040_op_oef2_a_get(arg0->w8, 4, arg2), arg1->m1F0, arg1->v170);
}

void func_001A1378(S2Obj1A *, s32, s32);

void func_001A0080(S2Obj1C *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   void *arg5, void *arg6, void *arg7, u32 arg8, s32 arg9)
{
    S2Obj1A *obj;

    if (func_001A2040(&arg0->sched.head) != 0) {
        obj = (S2Obj1A *)func_0019FF48(arg0);
    } else {
        obj = *(S2Obj1A **)((u8 *)arg0 + 0x24);
        if (arg9 == 0 && func_001A1400(obj) == 0) {
            return;
        }
    }
    rcefMainKickPar(arg0, obj, arg1, arg2);
    func_001A1378(obj, arg3, arg4);
    {
        u8 *d0 = (u8 *)obj + 0xD0;
        VU0_LQC2(31, 0, arg5);
        VU0_SQC2(31, 0, d0);
    }
    {
        u8 *d1 = (u8 *)obj + 0x100;
        VU0_LQC2(31, 0, arg6);
        VU0_SQC2(31, 0, d1);
    }
    {
        u8 *d2 = (u8 *)obj + 0x130;
        VU0_LQC2(31, 0, arg7);
        VU0_SQC2(31, 0, d2);
    }
    {
        u32 f = obj->flagsBC & 0xFFFFF00F;
        __asm__("" : "+r"(f));
        obj->flagsBC = (f & 0xFFFFEFFF) | arg8;
    }
}

typedef struct RcefColorTransition {
    u8 pad0[0x1C0];
    s32 mode;
    u8 pad1C4[12];
    Vec4 start;
    Vec4 end;
    s32 duration;
    s32 elapsed;
    u8 drawArgs[2];
    u8 pad1FA[2];
    s32 active;
    s32 field200;
} RcefColorTransition;

void func_001A01B0(RcefColorTransition *channel, const Vec4 *target, s32 duration)
{
    register s32 one __asm__("$7") = 1; /* DEBT(REG): one in $7 holds the active mode written to the transition channel. */
    register Vec4 *start __asm__("$2") = &channel->start; /* DEBT(REG): start in $2 holds the starting vector of the transition. */
    register Vec4 *end __asm__("$3"); /* DEBT(REG): end in $3 holds the ending vector of the transition. */

    __asm__ volatile("" : "+r"(one), "+r"(start)); /* DEBT(ORDER): Keep one, start live here before the store to channel->mode. */
    channel->mode = one;
    VU0_SQC2(0, 0, start);
    end = &channel->end;
    __asm__ volatile("" : "+r"(end)); /* DEBT(ORDER): Keep end live here before VU0_LQC2. */
    VU0_LQC2(31, 0, target);
    VU0_SQC2(31, 0, end);
    channel->duration = duration;
    channel->active = one;
    channel->field200 = 0;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): Keep memory accesses on their original side of the store to channel->elapsed. */
    channel->elapsed = 0;
}

void func_001A01E0(RcefColorTransition *channel, const Vec4 *from, const Vec4 *to, s32 duration)
{
    register s32 one __asm__("$8") = 1; /* DEBT(REG): one in $8 holds the active mode written to the transition channel. */
    register Vec4 *start __asm__("$2") = &channel->start; /* DEBT(REG): start in $2 holds the starting vector of the transition. */
    register Vec4 *end __asm__("$3"); /* DEBT(REG): end in $3 holds the ending vector of the transition. */

    __asm__ volatile("" : "+r"(one), "+r"(start)); /* DEBT(ORDER): Keep one, start live here before the store to channel->mode. */
    channel->mode = one;
    VU0_LQC2(31, 0, from);
    VU0_SQC2(31, 0, start);
    end = &channel->end;
    __asm__ volatile("" : "+r"(end)); /* DEBT(ORDER): Keep end live here before VU0_LQC2. */
    VU0_LQC2(31, 0, to);
    VU0_SQC2(31, 0, end);
    channel->active = one;
    channel->duration = duration;
    channel->elapsed = 0;
}

void func_001A0210(RcefColorTransition *channel)
{
    u_long128 tmp;
    register Vec4 *b __asm__("$3") = &channel->end; /* DEBT(FAKE) */ /* DEBT(REG): b in $3 holds the ending vector of the transition. */
    register Vec4 *a __asm__("$2"); /* DEBT(REG): a in $2 holds the starting vector of the transition. */

    VU0_LQC2(31, 0, b); /* DEBT(CAST) */
    VU0_SQC2(31, 0, &tmp);
    a = &channel->start;
    VU0_LQC2(31, 0, a);
    VU0_SQC2(31, 0, b);
    VU0_LQC2(31, 0, &tmp);
    VU0_SQC2(31, 0, a);
    channel->elapsed = 0;
    {
        register s32 one __asm__("$3") = 1; /* DEBT(FAKE) */
        channel->active = one;
    }
}

int func_001A0248(Chr *chr)
{
    int ret = -1;
    int i;

    for (i = 0; i < 15; i++) {
        if (MsGetChrHandle(i) == chr) {
            ret = i;
            break;
        }
    }
    if (ret == -1) {
        for (i = 20; i < 28; i++) {
            if (MsGetChrHandle(i) == chr) {
                ret = i;
                break;
            }
        }
    }
    return ret;
}

s32 _m2c_func_001A02D8_func_001A0308(s32 *) __asm__("func_001A0308");
extern s32 _m2c_func_001A02D8_D_00313CB0 __asm__("D_00313CB0");
void func_001A02D8(void) {
    _m2c_func_001A02D8_func_001A0308(&_m2c_func_001A02D8_D_00313CB0);
}

extern RcefColorTransition D_00313CB0;

void func_001A02E8(int a)
{
    D_00313CB0.field200 = a;
    if (a != 0) {
        D_00313CB0.mode = 3;
    }
}

void *func_001A04D8(int, void *, u32, u8, u8);
void *func_002B2F30(void *, u32, u8, u8);
void func_001A0700(int, u32, u8, u8);

void func_001A0308(void *arg0)
{
    RcefColorTransition *channel = arg0;
    float col[4];
    s32 cur = channel->elapsed;
    u32 a;

    if (cur == 0) {
        Vec4 *src = &channel->start;
        VU0_LQC2(31, 0, src);
        VU0_SQC2(31, 0, col);
    } else if (cur == channel->duration) {
        Vec4 *src = &channel->end;
        VU0_LQC2(31, 0, src);
        VU0_SQC2(31, 0, col);
    } else {
        register Vec4 *pE0 __asm__("$3") = &channel->end; /* DEBT(REG): pE0 in $3 holds the ending vector of the transition. */
        register Vec4 *pD0 __asm__("$2") = &channel->start; /* DEBT(REG): pD0 in $2 holds the starting vector of the transition. */
        register float f0 __asm__("$f0") = (float)cur;
        register float f1 __asm__("$f1") = (float)channel->duration; /* DEBT(REG): f1 in $f1 holds the converted duration used as the denominator of the interpolation fraction. */
        register float t __asm__("$f0") = f0 / f1;
        register u32 ti __asm__("$3");

        VU0_LQC2(31, 0, pE0);
        VU0_LQC2(30, 0, pD0);
        VU0_OP("vsub.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, col);
        MIPS_MFC1(ti, t);
        VU0_LQC2(31, 0, col);
        VU0_QMTC2_NI(30, ti);
        VU0_OP("vmulx.xyzw $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, col);
        VU0_LQC2(31, 0, col);
        VU0_LQC2(30, 0, pD0);
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, col);
    }
    a = (u32)(s32)col[3] & 0xFF;
    if (a != 0) {
        u32 g = (u32)(s32)col[1] & 0xFF;
        u32 b = (u32)(s32)col[2] & 0xFF;
        u32 r = (u32)(s32)col[0] & 0xFF;
        u32 ra = r | (a << 24);
        u32 bg = (b << 16) | (g << 8);
        u32 rgba = ra | bg;

        switch (channel->mode) {
        case 1:
            D_006A3BCC = func_001A04D8((int)channel, D_006A3BCC, rgba, channel->drawArgs[0], channel->drawArgs[1]);
            break;
        case 2:
            D_006A3BCC = func_002B2F30(D_006A3BCC, rgba, channel->drawArgs[0], channel->drawArgs[1]);
            break;
        case 3:
            func_001A0700((int)channel, rgba, channel->drawArgs[0], channel->drawArgs[1]);
            break;
        }
    }
    if (channel->active != 0) {
        s32 next = channel->elapsed + 1;
        s32 max = channel->duration;
        channel->elapsed = next;
        if (next > max) {
            channel->elapsed = max;
            channel->active = 0;
        }
    }
}

typedef struct RcefPktCtx {
    void *head;
    Qword *cur;
    u32 w08;
    u32 w0C;
} RcefPktCtx;

extern u64 D_006F2CE0[];
void func_0018FCE0(RcefPktCtx *);
void func_0018FD88(RcefPktCtx *, s32);
void func_0018FDD0(RcefPktCtx *);
void func_0018FE28(RcefPktCtx *);
void func_001A06A8(s32, s32);
void func_002B2DF0(void *, int, void *, int);

void *func_001A04D8(int prio, void *buf, u32 rgba, u8 alpha_lo, u8 alpha_hi)
{
    RcefPktCtx ctx;
    u32 xy[4];
    Qword *p;

    func_0018FCE0(&ctx);
    func_0018FD88(&ctx, (s32)buf);
    p = ctx.cur;
    p->ul64[0] = 0x1000000000000004UL;
    p->ul64[1] = 0xE;
    p++;
    p->ul64[0] = 0;
    p->ul64[1] = 0x47;
    p++;
    p->ul64[0] = 0x0000000131000108UL;
    p->ul64[1] = 0x4E;
    p++;
    p->ui32[0] = alpha_lo;
    p->ui32[1] = alpha_hi;
    p->ul64[1] = 0x42;
    p++;
    p->ul64[0] = rgba;
    p->ul64[1] = 1;
    p++;
    xy[0] = 0x7000;
    xy[1] = 0x7300;
    xy[2] = 0x9000;
    xy[3] = 0x8D00;
    p->ul64[0] = 0x2023400000000001UL;
    p->ul64[1] = 0x55;
    p++;
    p->ui32[0] = xy[0];
    p->ui32[1] = xy[1];
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;
    p->ui32[0] = xy[2];
    p->ui32[1] = xy[3];
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;
    p->ul64[0] = 0x1000000000000002UL;
    p->ul64[1] = 0xE;
    p++;
    p->ul64[0] = D_006F2CE0[6];
    p->ul64[1] = D_006F2CE0[7];
    p++;
    p->ul64[0] = D_006F2CE0[12];
    p->ul64[1] = D_006F2CE0[13];
    p++;
    ctx.cur = p;
    func_0018FDD0(&ctx);
    func_002B2DF0(func_001A06A8, prio, ctx.head, 1);
    return ctx.cur;
}

void func_001A06A8(s32 arg0, s32 arg1) {
    u32 *temp_16;

    temp_16 = func_002DB6D8(2);
    func_002F8660(0);
    func_002DBA28(temp_16, arg1);
    func_002DBF78((s32) temp_16, 0, 0);
}

void func_001A0700(int unused, u32 rgba, u8 alpha_lo, u8 alpha_hi)
{
    RcefPktCtx ctx;
    u32 xy[4];
    Qword *p;

    func_0018FCE0(&ctx);
    func_0018FD88(&ctx, D_00303550);
    p = ctx.cur;
    p->ul64[0] = 0x1000000000000004UL;
    p->ul64[1] = 0xE;
    p++;
    p->ul64[0] = 0;
    p->ul64[1] = 0x47;
    p++;
    p->ul64[0] = 0x0000000131000108UL;
    p->ul64[1] = 0x4E;
    p++;
    p->ui32[0] = alpha_lo;
    p->ui32[1] = alpha_hi;
    p->ul64[1] = 0x42;
    p++;
    p->ul64[0] = rgba;
    p->ul64[1] = 1;
    p++;
    xy[0] = 0x7000;
    xy[1] = 0x7300;
    xy[2] = 0x9000;
    xy[3] = 0x8D00;
    p->ul64[0] = 0x2023400000000001UL;
    p->ul64[1] = 0x55;
    p++;
    p->ui32[0] = xy[0];
    p->ui32[1] = xy[1];
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;
    p->ui32[0] = xy[2];
    p->ui32[1] = xy[3];
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;
    p->ul64[0] = 0x1000000000000002UL;
    p->ul64[1] = 0xE;
    p++;
    p->ul64[0] = D_006F2CE0[6];
    p->ul64[1] = D_006F2CE0[7];
    p++;
    p->ul64[0] = D_006F2CE0[12];
    p->ul64[1] = D_006F2CE0[13];
    p++;
    ctx.cur = p;
    func_0018FDD0(&ctx);
    func_0018FE28(&ctx);
}

typedef struct RcefBlurCtx {
    u8 pad0[0x224];
    s32 w224;
    s32 w228;
    s32 w22C;
    s32 w230;
    s32 w234;
} RcefBlurCtx;

void func_001AAC18(float a, float b);

void func_001A08A8(RcefMainCtx *o)
{
    int mode;
    int odd;
    int idx;
    float amp;
    float s;
    float x;
    float y;

    if (o->w220 == 0) {
        return;
    }
    mode = o->w204;
    if (mode == 0) {
        return;
    }
    odd = mode & 1;
    idx = (int)(o->f21C * 65536.0f / 6.2831854820251465f);
    s = eff_sin_t[((u32)(idx + 0x4000) >> 4) & 0xFFF];
    if (mode >= 3 && o->w20C > 0) {
        s *= (float)(o->w20C - o->w210) / (float)o->w20C;
    }
    amp = (float)(o->w214 + func_002EFD78() % o->w218);
    if (odd != 0) {
        x = s * amp;
        y = 0.0f;
    } else {
        x = 0.0f;
        y = s * amp;
    }
    o->f21C += o->f208;
    o->w210++;
    if (o->w210 <= o->w20C) {
        func_001AAC18(x, y);
        return;
    }
    func_001AAC18(0.0f, 0.0f);
    o->w220 = 0;
}

void func_001A0A10(void *p)
{
    RcefBlurCtx *o = p;
    int v;

    if (o->w234 == 0 || o->w224 == 0) {
        return;
    }
    v = o->w228;
    if (o->w224 == 2 && o->w22C > 0) {
        v = v * (o->w22C - o->w230) / o->w22C;
    }
    o->w230++;
    if (o->w230 <= o->w22C) {
        Sg_Blur(v);
        return;
    }
    Sg_Blur(0);
    o->w234 = 0;
}

s32 _m2c_func_001A0AB0_func_201E1B0(s32, s32, s32, s32) __asm__("func_201E1B0");
s32 _m2c_func_001A0AB0_func_201E210(s32, s32) __asm__("func_201E210");
void func_001A0AB0(void) {
    func_001A2058(0);
    func_001A2098(0);
    _m2c_func_001A0AB0_func_201E1B0(0, 0, 0, 0);
    _m2c_func_001A0AB0_func_201E210(0, 0);
    func_001A2388();
}

void *rcefObjNew(void)
{
    void *p = pppMemAlloc(D_006A3924, D_006A3924->sub, 0x490);

    rcefObjInit(p);
    return p;
}

void func_001A0B38(void *p)
{
    rcefObjProc(p);
    func_00267028(D_006A3924, D_006A3924->sub, p);
}

void rcefObjInit(void *p)
{
    S2Obj1A *o = p;

    func_002EF0D0(o, 0, 0x490);
    rcefTaskInit(&o->task);
    o->i13C = 0;
    o->i16C = 0;
    o->task.fnCleanup = rcefObjProc;
    o->task.fnExit = func_001A0C70;
    o->v130[2] = o->v130[1] = o->v130[0] = 1.0f;
    o->v160[2] = o->v160[1] = o->v160[0] = 1.0f;
    o->v170[2] = o->v170[1] = o->v170[0] = 1.0f;
    o->v170[3] = 1.0f;
    func_002DD128(o->m1B0);
    func_002DD128(o->m1F0);
    func_002DD128(o->m230);
    rcefParInit(o->b280);
    rcefAnimeInit(o->b330);
    func_001A19F0(o->b3C0);
}

void rcefObjProc(S2Obj1A *o) {
    func_001A14C8(o->b280);
    func_001A1778(o->b330);
    func_001A1A00(o->b3C0);
    func_001A1C40(&o->task);
}

void func_001A0C60(S2Obj1A *o) {
    o->flagsBC = 1;
}

void func_001A0C70(S2Obj1A *o) {
    rcefObjCalcLocalMatrix(o);
    func_001A0F58(o);
    rcefParProc(o->b280);
    func_001A17A0(o->b330);
    func_001A1A68(o->b3C0);
}

void rcMat4fSetScaleVec3f(float *, float *);
void rcVec3fMul(float *, float *, float *);
void op_rt_m_yxz(float *, float *, float *, float *);

void rcefObjCalcLocalMatrix(S2Obj1A *o)
{
    u8 *s4 = (u8 *)o;
    float m0[4][4];
    float rot[4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];
    float v1[4];
    float m3[4][4];
    float v2[4];
    u8 *pE0;
    register u8 *pD0 __asm__("$22");
    register float *pRot __asm__("$21");
    u8 *p100;
    u8 *p130;

    pE0 = s4 + 0xE0;
    {
        u8 *pF0 = s4 + 0xF0;
        VU0_LQC2_INPUTS(31, pE0, pF0, pE0);
        VU0_LQC2(30, 0, pF0);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, pE0);
    }
    pD0 = s4 + 0xD0;
    VU0_LQC2(31, 0, pD0);
    VU0_LQC2(30, 0, pE0);
    VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
    VU0_SQC2(31, 0, pD0);

    {
        register u8 *p110 __asm__("$2") = s4 + 0x110;
        register u8 *p120 __asm__("$3") = s4 + 0x120;
        VU0_LQC2(31, 0, p110);
        VU0_LQC2(30, 0, p120);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, p110);
        p100 = s4 + 0x100;
        VU0_LQC2(31, 0, p100);
        VU0_LQC2(30, 0, p110);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, p100);
    }
    {
        register u8 *p140 __asm__("$3") = s4 + 0x140;
        register u8 *p150 __asm__("$2") = s4 + 0x150;
        VU0_LQC2(31, 0, p140);
        VU0_LQC2(30, 0, p150);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, p140);
        p130 = s4 + 0x130;
        VU0_LQC2(31, 0, p130);
        VU0_LQC2(30, 0, p140);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, p130);
    }
    {
        register u8 *p180 __asm__("$4") = s4 + 0x180;
        register u8 *p190 __asm__("$3") = s4 + 0x190;
        register u8 *p170 __asm__("$2");
        VU0_LQC2(31, 0, p180);
        VU0_LQC2(30, 0, p190);
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, p180);
        p170 = s4 + 0x170;
        VU0_LQC2(31, 0, p170);
        VU0_LQC2(30, 0, p180);
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, p170);
    }
    {
        float k = 11.377778053283691f;
        u32 ki;
        pRot = rot;
        __asm__ volatile("" : "+r"(pRot));
        MIPS_MFC1(ki, k);
        VU0_LQC2(31, 0, p100);
        VU0_QMTC2_NI(30, ki);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, pRot);
    }
    func_002DD128(m0);
    rcMat4fSetScaleVec3f((float *)m0, (float *)p130);
    if (o->flagsBC & 0x2000) {
        float neg1 = -1.0f;
        register float *m1_2 __asm__("$18");
        u32 ni;
        func_002DD128(m1);
        v0[0] = v0[1] = v0[2] = v0[3] = 0.0f;
        op_rt_m_yxz((float *)m2, (float *)m0, pRot, v0);
        rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
        MIPS_MFC1(ni, neg1);
        VU0_LQC2(31, 0, pE0);
        VU0_QMTC2_NI(30, ni);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, v0);
        rcVec3fNormalize(v0);
        m1_2 = m1[2];
        __asm__ volatile("" : "+r"(m1_2));
        VU0_LQC2(31, 0, v0);
        VU0_SQC2(31, 0, m1_2);
        v1[0] = 0.0f;
        v1[1] = neg1;
        v1[2] = 0.0f;
        v1[3] = 0.0f;
        rcVec3fMul(m1[0], v0, v1);
        rcVec3fNormalize(m1[0]);
        rcVec3fMul(m1[1], m1[0], m1_2);
        rcVec3fNormalize(m1[1]);
        func_002DCE38(m0, m1, m2);
    }
    if (o->flagsBC & 0x4000) {
        rot[1] = 0.0f;
        rot[0] = 0.0f;
        func_002DD128(m3);
        v2[0] = v2[1] = v2[2] = v2[3] = 0.0f;
        op_rt_m_yxz((float *)m3, (float *)m3, pRot, v2);
        func_002DCE38(m0, m3, m0);
        func_002DCE38(m0, D_00313EF0, m0);
        rot[2] = 0.0f;
    }
    op_rt_m_yxz((float *)(s4 + 0x1B0), (float *)m0, pRot, (float *)pD0);
}

typedef struct {
    u64 pad0[0x17];
    u32 wB8;
    u32 pad_b0 : 8;
    u32 b8 : 1;
    u32 pad_b9 : 3;
    u32 b12 : 1;
} RcefFlagsObj;

extern void rcefObjCalcParentMatrix(S2Obj1A *o, float *m);

void func_001A0F58(S2Obj1A *o)
{
    RcefFlagsObj *f = (RcefFlagsObj *)o;

    if (!f->b12 || f->b8) {
        rcefObjCalcParentMatrix(o, o->m230);
        o->flagsBC |= 0x1000;
    }
    func_002DCE38(o->m1F0, o->m230, o->m1B0);
}

extern void func_001A2E10(int, int, float *);
extern void yiGetMatrixDObj(int, float *);

void rcefObjCalcParentMatrix(S2Obj1A *o, float *m)
{
    float v0[4];
    float v1[4];
    float v2[4];

    if ((o->flagsBC & 6) == 0) {
        if (o->pC0 != 0) {
            func_002DD0C0(m, o->pC0->m1F0);
        } else {
            func_002DD128(m);
        }
    } else if (o->flagsBC & 2) {
        func_001A2E10(o->f270, o->f274, m);
    } else {
        yiGetMatrixDObj(o->f270, m);
    }
    if (o->flagsBC & 0x20) {
        float *m2 = m + 8;
        VU0_LQC2(31, 0, m2);
        VU0_SQC2(31, 0, v0);
        v0[1] = 0.0f;
        rcVec3fNormalize(v0);
        if (v0[0] != 0.0f || v0[1] != 0.0f || v0[2] != 0.0f) {
            VU0_LQC2(31, 0, v0);
            VU0_SQC2(31, 0, m2);
            v1[0] = 0.0f;
            v1[1] = 1.0f;
            v1[2] = 0.0f;
            v1[3] = 0.0f;
            rcVec3fMul(m, v0, v1);
            rcVec3fMul(m + 4, m, m2);
        } else {
            func_002DD128(m);
        }
    }
    if (o->flagsBC & 0x10) {
        float *p1 = v1;
        float *m3;
        __asm__ volatile("" : "+r"(p1));
        m3 = m + 12;
        VU0_LQC2(31, 0, m3);
        VU0_SQC2(31, 0, p1);
        v2[0] = v2[1] = v2[2] = v2[3] = 0.0f;
        v2[1] = -func_00110288(rcefGetChrHandle(o->f270)) * 651.89862060546875f - 1024.0f;
        func_002DD128(m);
        op_rt_m_yxz(m, m, v2, p1);
    }
    if (o->flagsBC & 0x40) {
        m[0] = 1.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[3] = 0.0f;
        m[4] = 0.0f;
        m[5] = 1.0f;
        m[6] = 0.0f;
        m[7] = 0.0f;
        m[8] = 0.0f;
        m[9] = 0.0f;
        m[10] = 1.0f;
        m[11] = 0.0f;
    }
    if (!(o->flagsBC & 0x80)) {
        rcVec3fNormalize(m);
        rcVec3fNormalize(m + 4);
        rcVec3fNormalize(m + 8);
    }
}

void func_001A11F0(S2Obj1A *arg0, S2Obj1A *arg1) {
    S2Obj1A *temp_4;

    temp_4 = arg0->pC4;
    if (temp_4 == 0) {
        arg0->pC4 = arg1;
    } else {
        func_001A1238(temp_4, arg1);
    }
    arg1->pC0 = arg0;
}

void func_001A1238(S2Obj1A *arg0, S2Obj1A *arg1) {
    S2Obj1A *temp_2;
    S2Obj1A *var_3;
    S2Obj1A *var_4;

    var_4 = arg0;
    var_3 = var_4->pCC;
    if (var_3 != 0) {
        do {
            var_4 = var_3;
            temp_2 = var_4->pCC;
            var_3 = temp_2;
        } while (temp_2 != 0);
    }
    var_4->pCC = arg1;
    arg1->pC8 = var_4;
}

void func_001A1270(S2Obj1A *o)
{
    S2Obj1A *cur;
    S2Obj1A *next;
    S2Obj1A *tmp;

    cur = o->pC4;
    if (cur != 0) {
        if (o->pC0 != 0) {
            if (o->pC0->pC4 == o) {
                o->pC0->pC4 = cur;
            }
            do {
                cur->pC0 = o->pC0;
                cur = cur->pCC;
            } while (cur != 0);
        }
        if (o->pC8 != 0) {
            o->pC8->pCC = o->pC4;
            o->pC4->pC8 = o->pC8;
        }
        if (o->pCC != 0) {
            cur = o->pC4;
            next = cur->pCC;
            if (next != 0) {
                do {
                    cur = next;
                    tmp = cur->pCC;
                    next = tmp;
                } while (tmp != 0);
            }
            o->pCC->pC8 = cur;
            cur->pCC = o->pCC;
        }
    } else {
        if (o->pC0 != 0 && o->pC0->pC4 == o) {
            o->pC0->pC4 = o->pCC;
        }
        if (o->pC8 != 0) {
            o->pC8->pCC = o->pCC;
        }
        if (o->pCC != 0) {
            o->pCC->pC8 = o->pC8;
        }
    }
    o->pC8 = 0;
    o->pCC = 0;
    o->pC4 = 0;
    o->pC0 = 0;
}

void func_001A1378(S2Obj1A *o, int a, int b) {
    o->f270 = a;
    o->flagsBC = (o->flagsBC & ~6) | 2;
    o->f274 = b;
}

void func_001A13A0(S2Obj1A *o, int a, int b) {
    func_001A1378(o, a, Ch_OptposGetElement(rcefGetChrHandle(a), b, 0));
}

int func_001A1400(void *a) {
    Obj1A0B70 *o = a;

    return (o->flags280 & 1) ^ 1;
}

int func_001A1410(void *p) {
    Obj1A0B70 *o = p;

    return (o->flags330 & 1) ^ 1;
}

void func_001A1420(Obj1A0B70 *o, u32 flags) {
    func_001A1460(o);
    o->flagsBC |= flags;
}

void func_001A1460(Obj1A0B70 *o) {
    o->flagsBC &= 0xFFFFF00F;
}

void rcefParInit(R2Obj1A14 *o) {
    func_002EF0D0(o, 0, 0xB0);
    o->w6C = 1;
    o->f5C = 1.0f;
    o->fA0 = 1.0f;
    o->fA4 = 1.0f;
    o->fA8 = 1.0f;
    o->wAC = 0;
}

void func_001A14C8(void *b) {
}

void func_001A14D0(R2Obj1A14D0 *o, R2Tbl50 *tbl, int n, int a, int b, int c) {
    o->f0 = 1;
    o->f4 = (int)tbl;
    o->f8 = n;
    o->f70 = o->f74 = o->f78 = 1.0f;
    o->fC = tbl->ent[n].b;
    o->f90 = a;
    o->f94 = b;
    o->f98 = c;
}

typedef struct RcefParTbl {
    u8 pad00[0x10];
    s32 *ids;
    struct T6_LtRes *res;
    DataRef **tbl;
    struct T6_LtGrp *grp;
} RcefParTbl; /* DEBT(NAME) */

typedef struct RcefPart {
    u8 pad00[0x60];
    float len[3];
    u8 pad6C[4];
    s16 col[4];
    u8 pad78[8];
} RcefPart; /* DEBT(NAME) */

typedef struct RcefPar {
    u32 flags;
    RcefParTbl *tbl;
    s32 idx;
    void *fC;
    RcefPart part;
    void *mtx;
    float *scale;
    float *rgba;
    u8 pad9C[4];
    float sx, sy, sz;
} RcefPar; /* DEBT(NAME) */

/* DEBT(TYPE): local views; the shared headers declare these with conflicting element/argument types */
extern float D_006A3930_m[16] __asm__("D_006A3930");
extern float D_006A39B0_m[16] __asm__("D_006A39B0");
extern float D_006A3AB0_m[16] __asm__("D_006A3AB0");
extern float D_006A3BB0_v[4] __asm__("D_006A3BB0");
void _pppStartPart_(void *, int, int, int) __asm__("_pppStartPart");
void pppSetMatrix_(void *) __asm__("pppSetMatrix");
int _pppRunPart_(void *, int) __asm__("_pppRunPart");
void _pppAllFreePObject_(void *) __asm__("_pppAllFreePObject");
float rcVec3fLength_(void *) __asm__("rcVec3fLength");

void rcefParProc(void *b)
{
    RcefPar *o = b;
    HeapMgr *h;
    RcefParTbl *t;
    float *s;
    float *c;
    int i;
    RcefPart *pp;
    struct T6_LtRes *res;
    DataRef **tbl;
    struct T6_LtGrp *grp;

    if (o->flags & 1) {
        t = o->tbl;
        pp = &o->part;
        h = D_006A3924;
        res = t->res;
        tbl = t->tbl;
        grp = t->grp;
        h->res = res;
        h->tbl = tbl;
        h->grp = grp;
        if (!(o->flags & 2)) {
            D_006A3924 = h;
            _pppStartPart_(pp, 0x1000, t->ids[o->idx], 1);
            o->flags |= 2;
        }
        pppSetMatrix_(pp);
        if (o->mtx != 0) {
            func_002DD0C0(D_006A3930_m, o->mtx);
        }
        if ((s = o->scale) != 0) {
            D_006A3BB0_v[0] = s[0] * o->sx;
            D_006A3BB0_v[1] = s[1] * o->sy;
            D_006A3BB0_v[2] = s[2] * o->sz;
        }
        if ((c = o->rgba) != 0) {
            for (i = 0; i < 4; i++) {
                if (c[i] < 0.0f) {
                    pp->col[i] = 0;
                } else {
                    pp->col[i] = c[i] * 4096.0f;
                }
            }
        }
        pp->len[0] = rcVec3fLength_(D_006A3930_m);
        pp->len[1] = rcVec3fLength_(D_006A3930_m + 4);
        pp->len[2] = rcVec3fLength_(D_006A3930_m + 8);
        func_002DCE38(D_006A39B0_m, D_006A3970, D_006A3930_m);
        func_002DCE38(D_006A3AB0_m, D_006A3A70, D_006A39B0_m);
        /* Self-stores of the heap pointer (likely a heap-select macro): reload deletes them, but the %hi base and its
           copy stay allocated across the calls (s4/s8 in the frame). */
        D_006A3924 = D_006A3924;
        if (_pppRunPart_(pp, 0x30)) {
            D_006A3924 = D_006A3924;
            _pppAllFreePObject_(pp);
            o->flags = 0;
        }
    }
}


void rcefAnimeInit(Obj1A1740 *o) {
    func_002EF0D0(o, 0, 0x90);
    o->h44 = 0x200;
}

void func_001A1778(void *b) {
}

void func_001A1780(R2Rec1A17 *r, int a, int b, int c) {
    r->f0 = 1;
    r->f4 = a;
    r->f48 = b;
    r->f4C = c;
    r->f20 = r->f50;
}

void func_001A17A0(void *b) {
    u32 *o = b;

    if (*o & 1) {
        func_001A17E8(o);
        func_001A1948(o);
    }
}

extern u8 _m2c_func_001A17E8_D_006A3970[] __asm__("D_006A3970");
extern u8 _m2c_func_001A17E8_D_006A3A70[] __asm__("D_006A3A70");
/* DEBT(CAST) */
void func_001A17E8(u32 *o) {
    s16 *temp_20;
    s32 temp_19;
    s32 off;
    s32 temp_f0;
    s32 temp_f0_2;
    s32 temp_f1;
    s32 temp_f5;
    u32 *temp_17;
    u32 *temp_18;
    void *temp_2;

    temp_17 = ((u32 *)((u8 *)o + (0x50)));
    temp_19 = (*(s32 *)((u8 *)(o) + (4)));
    temp_18 = ((u32 *)((u8 *)o + (0x10)));
    off = ((*(s16 *)((u8 *)(o) + (0x42))) * 8) + 0x10;
    temp_20 = (s16 *)(temp_19 + off);
    func_002DCE38(temp_17, _m2c_func_001A17E8_D_006A3970, (*(void **)((u8 *)(o) + (0x48))));
    func_002DCE38(temp_17, _m2c_func_001A17E8_D_006A3A70, temp_17);
    temp_2 = (*(void **)((u8 *)(o) + (0x4C)));
    temp_f5 = (s32) ((*(float *)((u8 *)(temp_2) + (0))) * 128.0f);
    temp_f1 = (s32) ((*(float *)((u8 *)(temp_2) + (4))) * 128.0f);
    temp_f0_2 = (s32) ((*(float *)((u8 *)(temp_2) + (8))) * 128.0f);
    temp_f0 = (s32) ((*(float *)((u8 *)(temp_2) + (0xC))) * 128.0f);
    if (temp_f5 >= 0) {
        (*(s8 *)((u8 *)(temp_18) + (4))) = (s8) ((temp_f5 < 0x100) ? temp_f5 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_18) + (4))) = 0;
    }
    if (temp_f1 >= 0) {
        (*(s8 *)((u8 *)(temp_18) + (5))) = (s8) ((temp_f1 < 0x100) ? temp_f1 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_18) + (5))) = 0;
    }
    if (temp_f0_2 >= 0) {
        (*(s8 *)((u8 *)(temp_18) + (6))) = (s8) ((temp_f0_2 < 0x100) ? temp_f0_2 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_18) + (6))) = 0;
    }
    if (temp_f0 >= 0) {
        (*(s8 *)((u8 *)(temp_18) + (7))) = (s8) ((temp_f0 < 0x100) ? temp_f0 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_18) + (7))) = 0;
    }
    (*(u8 **)((u8 *)(temp_18) + (0x14))) = (u8 *) D_006A3BCC;
    D_006A3BCC = func_002CD590(temp_19 + *temp_20, temp_18, temp_f0_2, temp_f0);
}

typedef struct {
    s16 h0;
    s16 dur;
    s8 flags;
    u8 pad5[3];
} RcefAnimEnt;

typedef struct {
    u8 pad0[6];
    s16 count;
    u8 pad8[8];
    RcefAnimEnt ent[1];
} RcefAnimHdr;

typedef struct {
    u32 flags;
    RcefAnimHdr *hdr;
    u8 pad8[0x38];
    s16 h40;
    s16 h42;
    s16 h44;
} RcefAnime;

void func_001A1948(u32 *p)
{
    RcefAnime *o = (RcefAnime *)p;
    RcefAnimEnt *ent;

    ent = &o->hdr->ent[o->h42];
    o->h40 += o->h44;
    if (o->h40 >= ent->dur) {
        o->h40 -= ent->dur;
        o->h42++;
        if (o->h42 >= o->hdr->count) {
            if (ent->flags & 0x80) {
                o->h42 = 0;
                o->h40 = 0;
            } else {
                o->h42--;
                o->h40 = 0;
                o->flags &= ~1;
            }
        }
    }
}

void func_001A19F0(void *b) {
    func_002EF0D0(b, 0, 0xD0);
}

void func_001A1A00(void *b)
{
}

extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];

/* Draw request filled here and handed to op1_md_draw by func_001A1AB0.
   DEBT(NAME): guesses. DEBT(TYPE): the field types are chosen by what is stored in them, and they matter for the
   bytes: each pointer type is its own alias class, and the order of the stores follows from those classes. With
   p04 as an int (D_00303550 is declared s32), or with the object's pointers as void *, the order changes. */
typedef struct RcefDrawReq {
    int w00;
    void *p04; /* buffer address (D_00303550) */
    u8 b08;
    u8 pad09[0x17];
    void *p20;
    void *p24;
    void *p28;
    void *p2C;
    u8 pad30[0x40];
} RcefDrawReq;

/* The 0xD0-byte block cleared by func_001A19F0. DEBT(NAME): guesses. */
typedef struct RcefDrawObj {
    int w00;
    int *p04;   /* model, as op_oef2_a_get returns it */
    u8 pad08[8];
    RcefDrawReq req;
    float *p80; /* matrix */
    float *p84; /* four colour factors */
    u8 pad88[8];
    float m90[16];
} RcefDrawObj;

void func_001A1A08(RcefDrawObj *o, int *mdl, float *mtx, float *col)
{
    RcefDrawReq *req = &o->req;

    o->w00 = 1;
    o->p04 = mdl;
    o->p80 = mtx;
    o->p84 = col;
    req->w00 = 0x1C;
    req->p04 = (void *)D_00303550; /* DEBT(CAST) */
    req->b08 = 0x44;
    req->p20 = o->m90;
    req->p24 = D_006A3B70;
    req->p28 = D_006A3B30;
    req->p2C = mtx;
}

s32 _m2c_func_001A1A68_func_001A1AB0() __asm__("func_001A1AB0");
s32 _m2c_func_001A1A68_func_001A1BE8(s32 *) __asm__("func_001A1BE8");
void func_001A1A68(s32 *arg0) {
    if (*arg0 & 1) {
        _m2c_func_001A1A68_func_001A1AB0();
        _m2c_func_001A1A68_func_001A1BE8(arg0);
    }
}

extern u8 _m2c_func_001A1AB0_D_006A3970[] __asm__("D_006A3970");
extern u8 _m2c_func_001A1AB0_D_006A3A70[] __asm__("D_006A3A70");
u8 *_m2c_func_001A1AB0_op1_md_draw(s32, void *, s32, s32) __asm__("op1_md_draw");
/* DEBT(CAST) */
void func_001A1AB0(void *arg0) {
    s32 temp_f0;
    s32 temp_f0_2;
    s32 temp_f1;
    s32 temp_f5;
    void *temp_16;
    void *temp_17;
    void *temp_2;

    temp_17 = arg0 + 0x10;
    temp_16 = arg0 + 0x90;
    func_002DCE38(temp_16, _m2c_func_001A1AB0_D_006A3970, (*(void **)((u8 *)(arg0) + (0x80))));
    func_002DCE38(temp_16, _m2c_func_001A1AB0_D_006A3A70, temp_16);
    temp_2 = (*(void **)((u8 *)(arg0) + (0x84)));
    temp_f5 = (s32) ((*(float *)((u8 *)(temp_2) + (0))) * 128.0f);
    temp_f1 = (s32) ((*(float *)((u8 *)(temp_2) + (4))) * 128.0f);
    temp_f0_2 = (s32) ((*(float *)((u8 *)(temp_2) + (8))) * 128.0f);
    temp_f0 = (s32) ((*(float *)((u8 *)(temp_2) + (0xC))) * 128.0f);
    if (temp_f5 >= 0) {
        (*(s8 *)((u8 *)(temp_17) + (0x18))) = (s8) ((temp_f5 < 0x100) ? temp_f5 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_17) + (0x18))) = 0;
    }
    if (temp_f1 >= 0) {
        (*(s8 *)((u8 *)(temp_17) + (0x19))) = (s8) ((temp_f1 < 0x100) ? temp_f1 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_17) + (0x19))) = 0;
    }
    if (temp_f0_2 >= 0) {
        (*(s8 *)((u8 *)(temp_17) + (0x1A))) = (s8) ((temp_f0_2 < 0x100) ? temp_f0_2 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_17) + (0x1A))) = 0;
    }
    if (temp_f0 >= 0) {
        (*(s8 *)((u8 *)(temp_17) + (0x1B))) = (s8) ((temp_f0 < 0x100) ? temp_f0 : 0xFF);
    } else {
        (*(s8 *)((u8 *)(temp_17) + (0x1B))) = 0;
    }
    (*(u8 **)((u8 *)(temp_17) + (0x34))) = (u8 *) D_006A3BCC;
    D_006A3BCC = _m2c_func_001A1AB0_op1_md_draw((*(s32 *)((u8 *)(arg0) + (4))), temp_17, temp_f0_2, temp_f0);
}

void func_001A1BE8(void)
{
}

void rcefTaskInit(W3Task *t)
{
    func_002EF0D0(t, 0, sizeof(W3Task));
    t->flags |= 1;
    t->fnCleanup = func_001A1C40;
    t->prio = 0x8000;
}

void func_001A1C40(W3Task *t)
{
}

void rcefTaskProc(W3Task *t)
{
    do {
        t->flags &= ~2;
        if (t->fn[t->sp] != 0) {
            t->fn[t->sp](t);
        }
    } while (t->flags & 2);
    if (t->fnExit != 0 && !(t->flags & 4)) {
        t->fnExit(t);
    }
}

void func_001A1CE0(W3Task *t)
{
    if (t->fnCleanup != 0) {
        t->fnCleanup(t);
    }
}

void func_001A1D08(W3Task *t, W3TaskFn fn)
{
    t->fn[t->sp] = fn;
}

void func_001A1D20(W3Task *t, W3TaskFn fn)
{
    func_001A1D08(t, fn);
    t->flags |= 2;
}

void func_001A1D50(W3Task *t, W3TaskFn fn)
{
    if (t->sp < 7) {
        t->sp++;
        t->fn[t->sp] = fn;
    }
}

void func_001A1D78(W3Task *t, W3TaskFn fn)
{
    func_001A1D50(t, fn);
    t->flags |= 2;
}

void func_001A1DA8(W3Task *t)
{
    if (t->sp > 0) {
        t->sp--;
    }
}

void func_001A1DC0(W3Task *t)
{
    func_001A1DA8(t);
    t->flags |= 2;
}

void func_001A1DF0(W3Task *t, int n)
{
    if (n > 0) {
        func_001A1D50(t, func_001A1E40);
        t->frame[t->sp].count = n;
    }
}

void func_001A1E40(W3Task *t)
{
    t->frame[t->sp].count--;
    if (t->frame[t->sp].count <= 0) {
        func_001A1DC0(t);
    }
}

void rcefTaskKill(W3Task *t)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    func_001A1CE0(t);
    func_00267028(D_006A3924, D_006A3924->sub, t);
}

void func_001A1ED8(W3Sched *s)
{
    rcefTaskInit(&s->head);
    rcefTaskInit(&s->tail);
    s->head.next = &s->tail;
    s->tail.prio = 0xFFFF;
    s->head.prio = 0;
    s->tail.prev = &s->head;
    s->i178 = 0;
}

void func_001A1F28(W3Sched *s)
{
    while (s->tail.prev != &s->head) {
        rcefTaskKill(s->tail.prev);
    }
}

void rcefTaskCtrlProc(W3Task *t)
{
    W3Task *first;
    W3Task *cur;

    first = t;
    for (; t != 0; t = t->next) {
        rcefTaskProc(t);
    }
    t = first;
    while (t != 0) {
        if (t->flags & 4) {
            cur = t;
            t = t->next;
            rcefTaskKill(cur);
        } else {
            t = t->next;
        }
    }
}

void func_001A1FF0(W3Task *t, W3Task *n) {
    int prio; /* DEBT(FAKE): temp only steers the loop entry */

    for (; t != 0; t = t->next) {
        prio = t->prio;
        if (n->prio < prio) {
            t->prev->next = n;
            n->prev = t->prev;
            t->prev = n;
            n->next = t;
            break;
        }
    }
}

int func_001A2040(W3Sched *s)
{
    return s->head.next == &s->tail;
}

void func_001A2058(W3Task *t)
{
    if (func_0029B830(D_00313CB4) == 0) {
        func_001A1DC0(t);
    }
}

void func_001A2098(W3Task *t)
{
    if (MsEffectMotionLevel(D_00313CB4) != 0) {
        func_001A1DC0(t);
    }
}

void func_001A20D8(W3Task *t)
{
    if (func_001A1400(t) != 0) {
        func_001A1DC0(t);
    }
}

void func_001A2110(W3Task *t)
{
    if (func_001A1410(t) != 0) {
        func_001A1DC0(t);
    }
}

void func_001A2148(W3Task *t)
{
    if (MsEffectCheckMotion(t->frame[t->sp].count) == -1) {
        func_001A1DC0(t);
    }
}

void func_001A2198(W3Task *t)
{
    if (func_001D4578(t->frame[t->sp].count) == 0) {
        func_001A1DC0(t);
    }
}

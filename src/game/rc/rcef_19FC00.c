/* tu_169 0x19fc00-0x1a21e0: low; ~rcef (config/tu_map.tsv) */
#define Sg_Blur _hdr_Sg_Blur
#define MsGetEff2Chr _hdr_MsGetEff2Chr
#include "ffx/model_draw.h"
#include "ffx/dma_channel.h"
#include "common.h"
#include "ffx/oef2_range.h"
#include "ffx/gs_env.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_party_stats.h"
#include "vu0.h"
#undef MsGetEff2Chr
#undef Sg_Blur


void Sg_Blur(int);
int MsGetEff2Chr(int);


void func_0019FC00(RcefMainCtx *o, int a1, u8 *a2, int a3, int t0, u8 *t1, int t2, T6_PrOps **t3, HeapMgr *env)
{
    int i;

    pppInitEnv(env, 0, (void *)a3, t0);
    D_006A3924 = env;
    o->state = 0;
    o->eff_id = a1;
    o->res = (struct Oef2Hdr *)(a2 + 0x10);
    o->drawBuffer = t1;
    o->heap = env;
    o->par_count = t2;
    o->par_tbl = pppMemAlloc(&env->main, &env->sub, t2 * sizeof(*o->par_tbl));
    func_001A1ED8(&o->sched);
    if (rcefIsBattle() != 0) {
        s8 *list;

        o->caster = MsGetEff2Chr(a1);
        list = (s8 *)MsGetTargetSortList(a1, &o->target_count, 0);
        for (i = 0; i < o->target_count; i++) {
            o->targets[i] = list[i];
        }
    }
    o->frame = 0;
    o->color.drawArgs[0] = 0x44;
    for (i = 0; i < t2; i++) {
        FpPdtTbl *d;

        op_oef2_set2(o->res);
        d = op_oef2_a_get(o->res, 8, i);
        o->par_tbl[i] = d;
        o->heap->res = d->header.res;
        o->heap->tbl = d->header.tbl;
        o->heap->grp = d->header.grp;
        _pppInitData(&d->header, t3[i]);
    }
    if (FFXIsDebug() != 0 && FFXIsPC() != 0) {
        *(RcefMainCtx **)0x01B0003C = o;
    }
    func_002D02E8(o->res, 0, 1000, 2048);
    op_oef2_sound_cue_multi(o->res, 0, 1000, 2048);
}

void rcefMainProcRunAfter(void *p) {
    RcefMainCtx *o = p;
    HeapMgr *temp_4;
    void *temp_6;

    temp_4 = o->heap;
    temp_6 = o->par_tbl;
    D_006A3924 = temp_4;
    if (temp_6 != 0) {
        func_00267028(&temp_4->main, &temp_4->sub, temp_6);
        o->par_tbl = 0;
    }
    func_001A1F28(&o->sched);
}

void func_0019FE38(RcefMainCtx *o)
{
    D_006A3924 = o->heap;
}

void func_0019FE48(RcefMainCtx *o)
{
    D_006A3924 = o->heap;
}


extern float D_006A3970[16];
extern float D_006A3A70[16];
extern float D_00313EF0[16];
void func_002DCF48(void *dst, void *src);
void MsEffectTerminate(int key);

void func_001A08A8(RcefMainCtx *o);
void func_001A0A10(void *o);

void func_0019FE58(RcefMainCtx *o)
{
    W3Sched *sched = &o->sched;

    D_006A3924 = o->heap;
    func_001A9EE0(D_006A3970);
    func_001AACA0(D_006A3A70);
    func_002DD0C0(D_00313EF0, D_006A3970);
    D_00313EF0[12] = D_00313EF0[13] = D_00313EF0[14] = 0.0f;
    func_002DCF48(D_00313EF0, D_00313EF0);
    D_006A3BCC = o->drawBuffer;
    rcefTaskCtrlProc(&sched->head);
    if (func_001A2040(sched) != 0) {
        MsEffectTerminate(o->eff_id);
    }
    if (o->color.manual == 0) {
        func_001A0308(o);
    }
    func_001A08A8(o);
    func_001A0A10(o);
    o->frame++;
}

RcefObj *func_0019FF48(RcefMainCtx *o) {
    void *p = rcefObjNew();

    rcefObjInit(p);
    func_001A1FF0(&o->sched.head, p);
    return p;
}

RcefObj *func_0019FF90(RcefMainCtx *o, W3TaskFn fn) {
    void *p = func_0019FF48(o);

    func_001A1D08(p, fn);
    return p;
}

void func_001A14D0(RcefPar *o, FpPdtTbl *tbl, int n, void *a, void *b, void *c);
void func_001A1780(RcefAnimation *r, void *mdl, void *mtx, void *col);
void func_001A1A08(RcefDrawObj *o, int *mdl, float *mtx, float *col);

void rcefMainKickPar(RcefMainCtx *arg0, RcefObj *arg1, s32 arg2, s32 arg3) {
    func_001A14D0(&arg1->particle, arg0->par_tbl[arg2], arg3, arg1->worldMatrix, arg1->particleScale, arg1->rgba);
}

void func_001A0000(RcefMainCtx *arg0, RcefObj *arg1, s32 arg2) {
    func_001A1780(&arg1->animation, op_oef2_a_get(arg0->res, 4, arg2), arg1->worldMatrix, arg1->rgba);
}

void func_001A0040(RcefMainCtx *arg0, RcefObj *arg1, s32 arg2) {
    func_001A1A08(&arg1->draw, op_oef2_a_get(arg0->res, 4, arg2), arg1->worldMatrix, arg1->rgba);
}

void func_001A1378(RcefObj *, s32, s32);

void func_001A0080(RcefMainCtx *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   void *arg5, void *arg6, void *arg7, u32 arg8, s32 arg9)
{
    RcefObj *obj;

    if (func_001A2040(&arg0->sched) != 0) {
        obj = func_0019FF48(arg0);
    } else {
        obj = (RcefObj *)arg0->sched.head.next;
        if (arg9 == 0 && func_001A1400(obj) == 0) {
            return;
        }
    }
    rcefMainKickPar(arg0, obj, arg1, arg2);
    func_001A1378(obj, arg3, arg4);
    {
        float *d0 = obj->pos;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(arg5), "r"(d0)
                         : "memory");
    }
    {
        float *d1 = obj->rot;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(arg6), "r"(d1)
                         : "memory");
    }
    {
        float *d2 = obj->scale;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(arg7), "r"(d2)
                         : "memory");
    }
    {
        u32 f = obj->flagsBC & 0xFFFFF00F;
        obj->flagsBC = (f & 0xFFFFEFFF) | arg8;
    }
}

void func_001A01B0(RcefMainCtx *ctx, const Vec4 *target, s32 duration)
{
    s32 one = 1;
    Vec4 *start = &ctx->color.start;
    Vec4 *end;

    ctx->color.mode = one;
    __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(start) : "memory");
    end = &ctx->color.end;
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(target) : "memory");
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(end) : "memory");
    ctx->color.duration = duration;
    ctx->color.active = one;
    ctx->color.elapsed = 0;
    ctx->color.manual = 0;
}

void func_001A01E0(RcefMainCtx *ctx, const Vec4 *from, const Vec4 *to, s32 duration)
{
    s32 one = 1;

    ctx->color.mode = one;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(from), "r"(&ctx->color.start)
                     : "memory");
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(to), "r"(&ctx->color.end)
                     : "memory");
    ctx->color.active = one;
    ctx->color.duration = duration;
    ctx->color.elapsed = 0;
}

void func_001A0210(RcefMainCtx *ctx)
{
    u_long128 tmp;
    Vec4 *b = &ctx->color.end;
    Vec4 *a;

    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(b), "r"(&tmp)
                     : "memory");
    a = &ctx->color.start;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(a), "r"(b)
                     : "memory");
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(&tmp), "r"(a)
                     : "memory");
    ctx->color.elapsed = 0;
    ctx->color.active = 1;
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


void func_001A02D8(void) {
    func_001A0308(&D_00313CB0);
}

void func_001A02E8(int a)
{
    D_00313CB0.color.manual = a;
    if (a != 0) {
        D_00313CB0.color.mode = 3;
    }
}

void *func_001A04D8(int, void *, u32, u8, u8);
void *func_002B2F30(void *, u32, u8, u8);
void func_001A0700(int, u32, u8, u8);

void func_001A0308(RcefMainCtx *ctx)
{
    float col[4];
    s32 cur = ctx->color.elapsed;
    u32 a;

    if (cur == 0) {
        Vec4 *src = &ctx->color.start;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(src), "r"(col)
                         : "memory");
    } else if (cur == ctx->color.duration) {
        Vec4 *src = &ctx->color.end;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(src), "r"(col)
                         : "memory");
    } else {
        Vec4 *pE0 = &ctx->color.end;
        Vec4 *pD0 = &ctx->color.start;
        float t = (float)cur / (float)ctx->color.duration;

        __asm__ volatile("lqc2 $vf31, 0(%0)\n"
                         "lqc2 $vf30, 0(%1)\n"
                         "vsub.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2 $vf31, 0(%2)"
                         :
                         : "r"(pE0), "r"(pD0), "r"(col)
                         : "memory");
        __asm__ volatile("lqc2 $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyzw $vf31, $vf31, $vf30x\n"
                         "sqc2 $vf31, 0(%0)"
                         :
                         : "r"(col), "r"(t)
                         : "memory");
        __asm__ volatile("lqc2 $vf31, 0(%0)\n"
                         "lqc2 $vf30, 0(%1)\n"
                         "vadd.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2 $vf31, 0(%0)"
                         :
                         : "r"(col), "r"(pD0)
                         : "memory");
    }
    a = (u32)(s32)col[3] & 0xFF;
    if (a != 0) {
        u32 g = (u32)(s32)col[1] & 0xFF;
        u32 b = (u32)(s32)col[2] & 0xFF;
        u32 r = (u32)(s32)col[0] & 0xFF;
        u32 ra = r | (a << 24);
        u32 bg = (b << 16) | (g << 8);
        u32 rgba = ra | bg;

        switch (ctx->color.mode) {
        case 1:
            D_006A3BCC = func_001A04D8((int)ctx, D_006A3BCC, rgba, ctx->color.drawArgs[0], ctx->color.drawArgs[1]);
            break;
        case 2:
            D_006A3BCC = func_002B2F30(D_006A3BCC, rgba, ctx->color.drawArgs[0], ctx->color.drawArgs[1]);
            break;
        case 3:
            func_001A0700((int)ctx, rgba, ctx->color.drawArgs[0], ctx->color.drawArgs[1]);
            break;
        }
    }
    if (ctx->color.active != 0) {
        s32 next = ctx->color.elapsed + 1;
        s32 max = ctx->color.duration;
        ctx->color.elapsed = next;
        if (next > max) {
            ctx->color.elapsed = max;
            ctx->color.active = 0;
        }
    }
}

typedef struct RcefPktCtx {
    void *head;
    Qword *cur;
    u32 w08;
    u32 w0C;
} RcefPktCtx;

void func_0018FCE0(RcefPktCtx *);
struct R2Pkt;
void func_0018FD88(struct R2Pkt *b, void *p);
int func_0018FDD0(RcefPktCtx *);
void func_0018FE28(RcefPktCtx *);
void func_001A06A8(void *, void *);

void *func_001A04D8(int prio, void *buf, u32 rgba, u8 alpha_lo, u8 alpha_hi)
{
    RcefPktCtx ctx;
    u32 xy[4];
    Qword *p;

    func_0018FCE0(&ctx);
    func_0018FD88((struct R2Pkt *)&ctx, buf);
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
    p->ul64[0] = D_006F2CE0.zbuf.ad.data;
    p->ul64[1] = D_006F2CE0.zbuf.ad.reg;
    p++;
    p->ul64[0] = D_006F2CE0.test.ad.data;
    p->ul64[1] = D_006F2CE0.test.ad.reg;
    p++;
    ctx.cur = p;
    func_0018FDD0(&ctx);
    func_002B2DF0(func_001A06A8, (void *)prio, ctx.head, 1);
    return ctx.cur;
}

void func_001A06A8(void *priority, void *packet) {
    DmaChannel *temp_16;

    temp_16 = func_002DB6D8(2);
    func_002F8660(0);
    func_002DBA28(temp_16, packet);
    func_002DBF78(temp_16, 0, 0);
}

void func_001A0700(int unused, u32 rgba, u8 alpha_lo, u8 alpha_hi)
{
    RcefPktCtx ctx;
    u32 xy[4];
    Qword *p;

    func_0018FCE0(&ctx);
    func_0018FD88((struct R2Pkt *)&ctx, D_00303550);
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
    p->ul64[0] = D_006F2CE0.zbuf.ad.data;
    p->ul64[1] = D_006F2CE0.zbuf.ad.reg;
    p++;
    p->ul64[0] = D_006F2CE0.test.ad.data;
    p->ul64[1] = D_006F2CE0.test.ad.reg;
    p++;
    ctx.cur = p;
    func_0018FDD0(&ctx);
    func_0018FE28(&ctx);
}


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

    if (o->shake.active == 0) {
        return;
    }
    mode = o->shake.mode;
    if (mode == 0) {
        return;
    }
    odd = mode & 1;
    idx = (int)(o->shake.phase * 65536.0f / 6.2831854820251465f);
    s = eff_sin_t[((u32)(idx + 0x4000) >> 4) & 0xFFF];
    if (mode >= 3 && o->shake.duration > 0) {
        s *= (float)(o->shake.duration - o->shake.elapsed) / (float)o->shake.duration;
    }
    amp = (float)(o->shake.amplitude + func_002EFD78() % o->shake.randomRange);
    if (odd != 0) {
        x = s * amp;
        y = 0.0f;
    } else {
        x = 0.0f;
        y = s * amp;
    }
    o->shake.phase += o->shake.phaseStep;
    o->shake.elapsed++;
    if (o->shake.elapsed <= o->shake.duration) {
        func_001AAC18(x, y);
        return;
    }
    func_001AAC18(0.0f, 0.0f);
    o->shake.active = 0;
}

void func_001A0A10(void *p)
{
    RcefMainCtx *o = p;
    int v;

    if (o->blur.active == 0 || o->blur.mode == 0) {
        return;
    }
    v = o->blur.intensity;
    if (o->blur.mode == 2 && o->blur.duration > 0) {
        v = v * (o->blur.duration - o->blur.elapsed) / o->blur.duration;
    }
    o->blur.elapsed++;
    if (o->blur.elapsed <= o->blur.duration) {
        Sg_Blur(v);
        return;
    }
    Sg_Blur(0);
    o->blur.active = 0;
}

/* overlay-resident (0x2000000+) helpers */
void func_201E1B0(int a, int b, int c, int d);
void func_201E210(int a, int b);
void func_001A0AB0(void) {
    func_001A2058(0);
    func_001A2098(0);
    func_201E1B0(0, 0, 0, 0);
    func_201E210(0, 0);
    func_001A2388();
}

void *rcefObjNew(void)
{
    void *p = pppMemAlloc(&D_006A3924->main, &D_006A3924->sub, sizeof(RcefObj));

    rcefObjInit(p);
    return p;
}

void func_001A0B38(void *p)
{
    rcefObjProc(p);
    func_00267028(&D_006A3924->main, &D_006A3924->sub, p);
}

void rcefObjInit(void *p)
{
    RcefObj *o = p;

    func_002EF0D0(o, 0, sizeof(*o));
    rcefTaskInit(&o->task);
    o->scale[3] = 0;
    o->particleScale[3] = 0;
    o->task.fnCleanup = rcefObjProc;
    o->task.fnExit = func_001A0C70;
    o->scale[2] = o->scale[1] = o->scale[0] = 1.0f;
    o->particleScale[2] = o->particleScale[1] = o->particleScale[0] = 1.0f;
    o->rgba[2] = o->rgba[1] = o->rgba[0] = 1.0f;
    o->rgba[3] = 1.0f;
    func_002DD128(o->localMatrix);
    func_002DD128(o->worldMatrix);
    func_002DD128(o->parentMatrix);
    rcefParInit(&o->particle);
    rcefAnimeInit(&o->animation);
    func_001A19F0(&o->draw);
}

void rcefObjProc(RcefObj *o) {
    func_001A14C8(&o->particle);
    func_001A1778(&o->animation);
    func_001A1A00(&o->draw);
    func_001A1C40(&o->task);
}

void func_001A0C60(RcefObj *o) {
    o->flagsBC = 1;
}

void func_001A0C70(RcefObj *o) {
    rcefObjCalcLocalMatrix(o);
    func_001A0F58(o);
    rcefParProc(&o->particle);
    func_001A17A0(&o->animation);
    func_001A1A68(&o->draw);
}

void rcMat4fSetScaleVec3f(float *, float *);
void rcVec3fMul(float *, float *, float *);
void op_rt_m_yxz(float *, float *, float *, float *);

/* VU transfers operate on four floats and the scalar normalizer uses Vec4. */
typedef union RcefVector {
    float v[4];
    Vec4 vec;
} RcefVector;

void rcefObjCalcLocalMatrix(RcefObj *o)
{
    float *rot_acc;
    float m0[4][4];
    float rot[4];
    union { float v[4][4]; Vec4 rows[4]; } basis;
    float m2[4][4];
    RcefVector direction;
    float v1[4];
    float m3[4][4];
    float v2[4];
    float *vel;
    float *pos;
    float *pRot;
    float *angles;
    float *scale;

    vel = o->vel;
    {
        float *acc = o->acc;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyz $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(vel), "r"(acc)
                         : "memory");
    }
    pos = o->pos;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "vadd.xyz $vf31, $vf31, $vf30\n"
                     "sqc2     $vf31, 0(%0)"
                     :
                     : "r"(pos), "r"(vel)
                     : "memory");

    {
        float *rot_vel = o->rot_vel;
        rot_acc = o->rot_acc;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyz $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(rot_vel), "r"(rot_acc)
                         : "memory");
        angles = o->rot;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyz $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(angles), "r"(rot_vel)
                         : "memory");
    }
    {
        float *scale_vel = o->scale_vel;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyz $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(scale_vel), "r"(o->scale_acc)
                         : "memory");
        scale = o->scale;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyz $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(scale), "r"(scale_vel)
                         : "memory");
    }
    {
        float *rgba_vel = o->rgba_vel;
        rot_acc = o->rgba_acc;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(rgba_vel), "r"(rot_acc)
                         : "memory");
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(o->rgba), "r"(rgba_vel)
                         : "memory");
    }
    {
        float k = 11.377778053283691f;
        pRot = rot;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%2)"
                         :
                         : "r"(angles), "r"(k), "r"(pRot)
                         : "memory");
    }
    func_002DD128(m0);
    rcMat4fSetScaleVec3f((float *)m0, scale);
    if (o->flagsBC & 0x2000) {
        float neg1 = -1.0f;
        float *m1_2;
        u32 ni;
        func_002DD128(basis.v);
        direction.v[0] = direction.v[1] = direction.v[2] = direction.v[3] = 0.0f;
        op_rt_m_yxz((float *)m2, (float *)m0, pRot, direction.v);
        rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
        __asm__ volatile("mfc1     %0, %1\n"
                         "lqc2     $vf31, 0(%2)\n"
                         "qmtc2.ni %0, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%3)"
                         : "=&r"(ni)
                         : "f"(neg1), "r"(vel), "r"(direction.v)
                         : "memory");
        rcVec3fNormalize(&direction.vec);
        m1_2 = basis.v[2];
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(direction.v), "r"(m1_2)
                         : "memory");
        v1[0] = 0.0f;
        v1[1] = neg1;
        v1[2] = 0.0f;
        v1[3] = 0.0f;
        rcVec3fMul(basis.v[0], direction.v, v1);
        rcVec3fNormalize(&basis.rows[0]);
        rcVec3fMul(basis.v[1], basis.v[0], m1_2);
        rcVec3fNormalize(&basis.rows[1]);
        func_002DCE38(m0, basis.v, m2);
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
    op_rt_m_yxz(o->localMatrix, (float *)m0, pRot, pos);
}

typedef struct {
    u64 pad0[0x17];
    u32 wB8;
    u32 pad_b0 : 8;
    u32 b8 : 1;
    u32 pad_b9 : 3;
    u32 b12 : 1;
} RcefFlagsObj;

extern void rcefObjCalcParentMatrix(RcefObj *o, Vec4 *rows);

void func_001A0F58(RcefObj *o)
{
    RcefFlagsObj *f = (RcefFlagsObj *)o;

    if (!f->b12 || f->b8) {
        rcefObjCalcParentMatrix(o, o->parentMatrix);
        o->flagsBC |= 0x1000;
    }
    func_002DCE38(o->worldMatrix, o->parentMatrix, o->localMatrix);
}

extern void func_001A2E10(int, int, float *);
extern int yiGetMatrixDObj(int, float *);

void rcefObjCalcParentMatrix(RcefObj *o, Vec4 *rows)
{
    RcefVector direction;
    float v1[4];
    float v2[4];

    if ((o->flagsBC & 6) == 0) {
        if (o->parent != 0) {
            func_002DD0C0(rows, o->parent->worldMatrix);
        } else {
            func_002DD128(rows);
        }
    } else if (o->flagsBC & 2) {
        func_001A2E10(o->character, o->optPos, (float *)rows);
    } else {
        yiGetMatrixDObj(o->character, (float *)rows);
    }
    if (o->flagsBC & 0x20) {
        float *m2 = (float *)&rows[2];
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(m2), "r"(direction.v)
                         : "memory");
        direction.v[1] = 0.0f;
        rcVec3fNormalize(&direction.vec);
        if (direction.v[0] != 0.0f || direction.v[1] != 0.0f || direction.v[2] != 0.0f) {
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "sqc2     $vf31, 0(%1)"
                             :
                             : "r"(direction.v), "r"(m2)
                             : "memory");
            v1[0] = 0.0f;
            v1[1] = 1.0f;
            v1[2] = 0.0f;
            v1[3] = 0.0f;
            rcVec3fMul((float *)rows, direction.v, v1);
            rcVec3fMul((float *)&rows[1], (float *)rows, m2);
        } else {
            func_002DD128(rows);
        }
    }
    if (o->flagsBC & 0x10) {
        float *p1 = v1;
        float *m3;
        m3 = (float *)&rows[3];
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(m3), "r"(p1)
                         : "memory");
        v2[0] = v2[1] = v2[2] = v2[3] = 0.0f;
        v2[1] = -func_00110288(rcefGetChrHandle(o->character)) * 651.89862060546875f - 1024.0f;
        func_002DD128(rows);
        op_rt_m_yxz((float *)rows, (float *)rows, v2, p1);
    }
    if (o->flagsBC & 0x40) {
        rows[0].x = 1.0f;
        rows[0].y = 0.0f;
        rows[0].z = 0.0f;
        rows[0].w = 0.0f;
        rows[1].x = 0.0f;
        rows[1].y = 1.0f;
        rows[1].z = 0.0f;
        rows[1].w = 0.0f;
        rows[2].x = 0.0f;
        rows[2].y = 0.0f;
        rows[2].z = 1.0f;
        rows[2].w = 0.0f;
    }
    if (!(o->flagsBC & 0x80)) {
        rcVec3fNormalize(&rows[0]);
        rcVec3fNormalize(&rows[1]);
        rcVec3fNormalize(&rows[2]);
    }
}

void func_001A1238(RcefObj *first, RcefObj *sibling);

void func_001A11F0(RcefObj *arg0, RcefObj *arg1) {
    RcefObj *temp_4;

    temp_4 = arg0->firstChild;
    if (temp_4 == 0) {
        arg0->firstChild = arg1;
    } else {
        func_001A1238(temp_4, arg1);
    }
    arg1->parent = arg0;
}

void func_001A1238(RcefObj *arg0, RcefObj *arg1) {
    RcefObj *temp_2;
    RcefObj *var_3;
    RcefObj *var_4;

    var_4 = arg0;
    var_3 = var_4->nextSibling;
    if (var_3 != 0) {
        do {
            var_4 = var_3;
            temp_2 = var_4->nextSibling;
            var_3 = temp_2;
        } while (temp_2 != 0);
    }
    var_4->nextSibling = arg1;
    arg1->prevSibling = var_4;
}

void func_001A1270(RcefObj *o)
{
    RcefObj *cur;
    RcefObj *next;
    RcefObj *tmp;

    cur = o->firstChild;
    if (cur != 0) {
        if (o->parent != 0) {
            if (o->parent->firstChild == o) {
                o->parent->firstChild = cur;
            }
            do {
                cur->parent = o->parent;
                cur = cur->nextSibling;
            } while (cur != 0);
        }
        if (o->prevSibling != 0) {
            o->prevSibling->nextSibling = o->firstChild;
            o->firstChild->prevSibling = o->prevSibling;
        }
        if (o->nextSibling != 0) {
            cur = o->firstChild;
            next = cur->nextSibling;
            if (next != 0) {
                do {
                    cur = next;
                    tmp = cur->nextSibling;
                    next = tmp;
                } while (tmp != 0);
            }
            o->nextSibling->prevSibling = cur;
            cur->nextSibling = o->nextSibling;
        }
    } else {
        if (o->parent != 0 && o->parent->firstChild == o) {
            o->parent->firstChild = o->nextSibling;
        }
        if (o->prevSibling != 0) {
            o->prevSibling->nextSibling = o->nextSibling;
        }
        if (o->nextSibling != 0) {
            o->nextSibling->prevSibling = o->prevSibling;
        }
    }
    o->prevSibling = 0;
    o->nextSibling = 0;
    o->firstChild = 0;
    o->parent = 0;
}

void func_001A1378(RcefObj *o, int a, int b) {
    o->character = a;
    o->flagsBC = (o->flagsBC & ~6) | 2;
    o->optPos = b;
}

void func_001A13A0(RcefObj *o, int a, int b) {
    func_001A1378(o, a, Ch_OptposGetElement(rcefGetChrHandle(a), b, 0));
}

int func_001A1400(void *a) {
    RcefObj *o = a;

    return (o->particle.flags & 1) ^ 1;
}

int func_001A1410(void *p) {
    RcefObj *o = p;

    return (o->animation.flags & 1) ^ 1;
}

void func_001A1420(RcefObj *o, u32 flags) {
    func_001A1460(o);
    o->flagsBC |= flags;
}

void func_001A1460(RcefObj *o) {
    o->flagsBC &= 0xFFFFF00F;
}

void rcefParInit(RcefPar *o) {
    func_002EF0D0(o, 0, sizeof(*o));
    o->part.pose.angles[3] = 1;
    o->part.pose.position.w = 1.0f;
    o->sx = 1.0f;
    o->sy = 1.0f;
    o->sz = 1.0f;
    o->wAC = 0;
}

void func_001A14C8(void *b) {
}

void func_001A14D0(RcefPar *o, FpPdtTbl *tbl, int n, void *a, void *b, void *c) {
    o->flags = 1;
    o->tbl = tbl;
    o->idx = n;
    o->part.pose.scale[0] = o->part.pose.scale[1] = o->part.pose.scale[2] = 1.0f;
    o->entry = &tbl->ents[n];
    o->mtx = a;
    o->scale = b;
    o->rgba = c;
}

void rcefParProc(void *b)
{
    RcefPar *o = b;
    HeapMgr *h;
    HeapCfg *t;
    float *s;
    float *c;
    int i;
    Slot80 *pp;
    struct T6_LtRes *res;
    ShapeAnimation **tbl;
    struct T6_LtGrp *grp;

    if (o->flags & 1) {
        t = &o->tbl->header;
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
            _pppStartPart(pp, 0x1000, t->parts[o->idx], 1);
            o->flags |= 2;
        }
        pppSetMatrix(pp);
        if (o->mtx != 0) {
            func_002DD0C0(D_006A3930, o->mtx);
        }
        if ((s = o->scale) != 0) {
            D_006A3BB0.x = s[0] * o->sx;
            D_006A3BB0.y = s[1] * o->sy;
            D_006A3BB0.z = s[2] * o->sz;
        }
        if ((c = o->rgba) != 0) {
            for (i = 0; i < 4; i++) {
                if (c[i] < 0.0f) {
                    pp->scale[i] = 0;
                } else {
                    pp->scale[i] = c[i] * 4096.0f;
                }
            }
        }
        pp->pose.scale[0] = rcVec3fLength(&D_006A3930->basis[0]);
        pp->pose.scale[1] = rcVec3fLength(&D_006A3930->basis[1]);
        pp->pose.scale[2] = rcVec3fLength(&D_006A3930->basis[2]);
        func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
        func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
        /* Self-stores of the heap pointer (likely a heap-select macro): reload deletes them, but the %hi base and its
           copy stay allocated across the calls (s4/s8 in the frame). */
        D_006A3924 = D_006A3924;
        if (_pppRunPart(pp, 0x30)) {
            D_006A3924 = D_006A3924;
            _pppAllFreePObject(pp);
            o->flags = 0;
        }
    }
}


void rcefAnimeInit(RcefAnimation *o) {
    func_002EF0D0(o, 0, sizeof(*o));
    o->step = 0x200;
}

void func_001A1778(void *b) {
}

void func_001A1780(RcefAnimation *r, void *mdl, void *mtx, void *col) {
    r->flags = 1;
    r->animation = mdl;
    r->matrix = mtx;
    r->color = col;
    r->draw.matrix = r->transformed;
}

void func_001A17A0(void *b) {
    RcefAnimation *o = b;

    if (o->flags & 1) {
        func_001A17E8(o);
        func_001A1948(o);
    }
}

void func_001A17E8(RcefAnimation *o) {
    ShapeAnimation *anim = o->animation;
    ShapeDrawParams *draw = &o->draw;
    ShapeFrame *frame = &anim->frames[o->frame];
    float *matrix = o->transformed;
    float *color;
    int red, green, blue, alpha;

    func_002DCE38(matrix, D_006A3970, o->matrix);
    func_002DCE38(matrix, D_006A3A70, matrix);
    color = o->color;
    red = (int)(color[0] * 128.0f);
    green = (int)(color[1] * 128.0f);
    blue = (int)(color[2] * 128.0f);
    alpha = (int)(color[3] * 128.0f);
    if (red >= 0) {
        draw->color.channel[0] = red < 256 ? red : 255;
    } else {
        draw->color.channel[0] = 0;
    }
    if (green >= 0) {
        draw->color.channel[1] = green < 256 ? green : 255;
    } else {
        draw->color.channel[1] = 0;
    }
    if (blue >= 0) {
        draw->color.channel[2] = blue < 256 ? blue : 255;
    } else {
        draw->color.channel[2] = 0;
    }
    if (alpha >= 0) {
        draw->color.channel[3] = alpha < 256 ? alpha : 255;
    } else {
        draw->color.channel[3] = 0;
    }
    draw->packet = D_006A3BCC;
    D_006A3BCC = func_002CD590(shapePacketAt(anim, frame->offset), draw);
}

void func_001A1948(RcefAnimation *o)
{
    ShapeFrame *frame = &o->animation->frames[o->frame];

    o->elapsed += o->step;
    if (o->elapsed >= frame->duration) {
        o->elapsed -= frame->duration;
        o->frame++;
        if (o->frame >= o->animation->packetCount) {
            if (frame->flags & 0x80) {
                o->frame = 0;
                o->elapsed = 0;
            } else {
                o->frame--;
                o->elapsed = 0;
                o->flags &= ~1;
            }
        }
    }
}

void func_001A19F0(RcefDrawObj *b) {
    func_002EF0D0(b, 0, sizeof(*b));
}

void func_001A1A00(void *b)
{
}


void func_001A1A08(RcefDrawObj *o, int *mdl, float *mtx, float *col)
{
    OpMdDrawReq *req = &o->draw.request;

    o->flags = 1;
    o->model = mdl;
    o->matrix = mtx;
    o->color = col;
    req->flags = 0x1C;
    req->workBuffer = D_00303550;
    /* The EE writes only the low byte of drawId. */
    ((u8 *)&req->drawId)[0] = 0x44;
    req->matrix = o->transformed;
    req->lightColors = D_006A3B70.vectors;
    req->lightPositions = D_006A3B30.vectors;
    req->localMatrix = mtx;
}

void func_001A1AB0(RcefDrawObj *effect);
void func_001A1BE8(RcefDrawObj *unused);
void func_001A1A68(RcefDrawObj *arg0) {
    if (arg0->flags & 1) {
        func_001A1AB0(arg0);
        func_001A1BE8(arg0);
    }
}

static inline void storeEffectChannel(u8 *dst, s32 value)
{
    if (value >= 0) {
        *dst = value < 0x100 ? value : 0xFF;
    } else {
        *dst = 0;
    }
}

void func_001A1AB0(RcefDrawObj *effect) {
    OpMdDrawReq *request = &effect->draw.request;
    float (*transform)[4] = effect->transformed;
    float *color;
    s32 r, g, b, a;

    func_002DCE38(transform, D_006A3970, effect->matrix);
    func_002DCE38(transform, D_006A3A70, transform);
    color = effect->color;
    r = (s32)(color[0] * 128.0f);
    g = (s32)(color[1] * 128.0f);
    b = (s32)(color[2] * 128.0f);
    a = (s32)(color[3] * 128.0f);
    if (r >= 0) {
        request->color.channel[0] = r < 0x100 ? r : 0xFF;
    } else {
        request->color.channel[0] = 0;
    }
    storeEffectChannel(&request->color.channel[1], g);
    storeEffectChannel(&request->color.channel[2], b);
    storeEffectChannel(&request->color.channel[3], a);
    request->packet = D_006A3BCC;
    D_006A3BCC = op1_md_draw((OmdH *)effect->model, request);
}

void func_001A1BE8(RcefDrawObj *unused)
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
    func_00267028(&D_006A3924->main, &D_006A3924->sub, t);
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
    for (; t != 0; t = t->next) {
        if (t->prio > n->prio) {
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
    if (func_0029B830(D_00313CB0.eff_id) == 0) {
        func_001A1DC0(t);
    }
}

void func_001A2098(W3Task *t)
{
    if (MsEffectMotionLevel(D_00313CB0.eff_id) != 0) {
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

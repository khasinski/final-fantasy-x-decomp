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


void rcefMainInit(RcefMainCtx *o, int a1, u8 *a2, int a3, int t0, u8 *t1, int t2, T6_PrOps **t3, HeapMgr *env)
{
    int i;

    pppInitEnv(env, 0, (void *)a3, t0);
    g_PppCurrentHeapMgr = env;
    o->state = 0;
    o->eff_id = a1;
    o->res = (struct Oef2Hdr *)(a2 + 0x10);
    o->drawBuffer = t1;
    o->heap = env;
    o->par_count = t2;
    o->par_tbl = pppMemAlloc(&env->main, &env->sub, t2 * sizeof(*o->par_tbl));
    rcefTaskCtrlInit(&o->sched);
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
        o->heap->res = DISC_PTR(struct T6_LtRes, d->header.res);
        o->heap->tbl = DISC_PTR(DISC_WORD(ShapeAnimation), d->header.tbl);
        o->heap->grp = DISC_PTR(struct T6_LtGrp, d->header.grp);
        _pppInitData(&d->header, t3[i]);
    }
    if (FFXIsDebug() != 0 && FFXIsPC() != 0) {
        *(RcefMainCtx **)0x01B0003C = o;
    }
    op_oef2_tex_clut_cue_multi(o->res, 0, 1000, 2048);
    op_oef2_sound_cue_multi(o->res, 0, 1000, 2048);
}

void rcefMainFini(void *p) {
    RcefMainCtx *o = p;
    HeapMgr *temp_4;
    void *temp_6;

    temp_4 = o->heap;
    temp_6 = o->par_tbl;
    g_PppCurrentHeapMgr = temp_4;
    if (temp_6 != 0) {
        pppMemFree(&temp_4->main, &temp_4->sub, temp_6);
        o->par_tbl = 0;
    }
    rcefTaskCtrlFini(&o->sched);
}

void rcefMainSetEnv(RcefMainCtx *o)
{
    g_PppCurrentHeapMgr = o->heap;
}

void rcefMainSetEnv2(RcefMainCtx *o)
{
    g_PppCurrentHeapMgr = o->heap;
}


extern float g_pppCameraMatrix[16];
extern float g_pppScreenMatrix[16];
extern float D_00313EF0[16];
void sceVu0InversMatrix(void *dst, void *src);
void MsEffectTerminate(int key);

void rcefScreenShake(RcefMainCtx *o);
void rcefBlurUpdate(void *o);

void rcefMainProcRunAfter(RcefMainCtx *o)
{
    W3Sched *sched = &o->sched;

    g_PppCurrentHeapMgr = o->heap;
    MsCopyCameraMatrix(g_pppCameraMatrix);
    MsCopyScreenMatrix(g_pppScreenMatrix);
    sceVu0CopyMatrix(D_00313EF0, g_pppCameraMatrix);
    D_00313EF0[12] = D_00313EF0[13] = D_00313EF0[14] = 0.0f;
    sceVu0InversMatrix(D_00313EF0, D_00313EF0);
    g_pppPacketPtr = o->drawBuffer;
    rcefTaskCtrlProc(&sched->head);
    if (rcefTaskCtrlIsEnd(sched) != 0) {
        MsEffectTerminate(o->eff_id);
    }
    if (o->color.manual == 0) {
        rcefColorUpdate(o);
    }
    rcefScreenShake(o);
    rcefBlurUpdate(o);
    o->frame++;
}

RcefObj *rcefMainCreateObj(RcefMainCtx *o) {
    void *p = rcefObjNew();

    rcefObjInit(p);
    rcefTaskCtrlAdd(&o->sched.head, p);
    return p;
}

RcefObj *rcefMainCreateTask(RcefMainCtx *o, W3TaskFn fn) {
    void *p = rcefMainCreateObj(o);

    rcefTaskSetSeq(p, fn);
    return p;
}

void rcefParSetup(RcefPar *o, FpPdtTbl *tbl, int n, void *a, void *b, void *c);
void rcefAnimeStart(RcefAnimation *r, void *mdl, void *mtx, void *col);
void rcefSetupDraw(RcefDrawObj *o, int *mdl, float *mtx, float *col);

void rcefMainKickPar(RcefMainCtx *arg0, RcefObj *arg1, s32 arg2, s32 arg3) {
    rcefParSetup(&arg1->particle, arg0->par_tbl[arg2], arg3, arg1->worldMatrix, arg1->particleScale, arg1->rgba);
}

void rcefObjAnimeStart(RcefMainCtx *arg0, RcefObj *arg1, s32 arg2) {
    rcefAnimeStart(&arg1->animation, op_oef2_a_get(arg0->res, 4, arg2), arg1->worldMatrix, arg1->rgba);
}

void rcefObjSetupDraw(RcefMainCtx *arg0, RcefObj *arg1, s32 arg2) {
    rcefSetupDraw(&arg1->draw, op_oef2_a_get(arg0->res, 4, arg2), arg1->worldMatrix, arg1->rgba);
}

void rcefObjAttachChr(RcefObj *, s32, s32);

void rcefMainSetPar(RcefMainCtx *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   void *arg5, void *arg6, void *arg7, u32 arg8, s32 arg9)
{
    RcefObj *obj;

    if (rcefTaskCtrlIsEnd(&arg0->sched) != 0) {
        obj = rcefMainCreateObj(arg0);
    } else {
        obj = (RcefObj *)arg0->sched.head.next;
        if (arg9 == 0 && rcefObjIsParEnd(obj) == 0) {
            return;
        }
    }
    rcefMainKickPar(arg0, obj, arg1, arg2);
    rcefObjAttachChr(obj, arg3, arg4);
    {
        float *d0 = obj->pos;
        VU0_COPY_VEC_VF31(d0, arg5);
    }
    {
        float *d1 = obj->rot;
        VU0_COPY_VEC_VF31(d1, arg6);
    }
    {
        float *d2 = obj->scale;
        VU0_COPY_VEC_VF31(d2, arg7);
    }
    {
        u32 f = obj->flagsBC & 0xFFFFF00F;
        obj->flagsBC = (f & 0xFFFFEFFF) | arg8;
    }
}

void rcefWorkSetFromVf00(RcefMainCtx *ctx, const Vec4 *target, s32 duration)
{
    s32 one = 1;
    Vec4 *start = &ctx->color.start;
    Vec4 *end;

    ctx->color.mode = one;
    VU0_STORE_UNIT_W(start);
    end = &ctx->color.end;
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(target) : "memory");
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(end) : "memory");
    ctx->color.duration = duration;
    ctx->color.active = one;
    ctx->color.elapsed = 0;
    ctx->color.manual = 0;
}

void rcefWorkSet(RcefMainCtx *ctx, const Vec4 *from, const Vec4 *to, s32 duration)
{
    s32 one = 1;

    ctx->color.mode = one;
    VU0_COPY_VEC_VF31(&ctx->color.start, from);
    VU0_COPY_VEC_VF31(&ctx->color.end, to);
    ctx->color.active = one;
    ctx->color.duration = duration;
    ctx->color.elapsed = 0;
}

void rcefWorkSwap(RcefMainCtx *ctx)
{
    u_long128 tmp;
    Vec4 *b = &ctx->color.end;
    Vec4 *a;

    VU0_COPY_VEC_VF31(&tmp, b);
    a = &ctx->color.start;
    VU0_COPY_VEC_VF31(b, a);
    VU0_COPY_VEC_VF31(a, &tmp);
    ctx->color.elapsed = 0;
    ctx->color.active = 1;
}

int rcbgChrHandleIndex(Chr *chr)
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


void rcefMainColorUpdate(void) {
    rcefColorUpdate(&D_00313CB0);
}

void rcefColorSetManual(int a)
{
    D_00313CB0.color.manual = a;
    if (a != 0) {
        D_00313CB0.color.mode = 3;
    }
}

void *rcefColorDrawBuffered(int, void *, u32, u8, u8);
void *op_flash_ot(void *, u32, u8, u8);
void rcefColorDrawImmediate(int, u32, u8, u8);

void rcefColorUpdate(RcefMainCtx *ctx)
{
    float col[4];
    s32 cur = ctx->color.elapsed;
    u32 a;

    if (cur == 0) {
        Vec4 *src = &ctx->color.start;
        VU0_COPY_VEC_VF31(col, src);
    } else if (cur == ctx->color.duration) {
        Vec4 *src = &ctx->color.end;
        VU0_COPY_VEC_VF31(col, src);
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
            g_pppPacketPtr = rcefColorDrawBuffered((int)ctx, g_pppPacketPtr, rgba, ctx->color.drawArgs[0], ctx->color.drawArgs[1]);
            break;
        case 2:
            g_pppPacketPtr = op_flash_ot(g_pppPacketPtr, rgba, ctx->color.drawArgs[0], ctx->color.drawArgs[1]);
            break;
        case 3:
            rcefColorDrawImmediate((int)ctx, rgba, ctx->color.drawArgs[0], ctx->color.drawArgs[1]);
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

void rcPacketDataInit(RcefPktCtx *);
struct R2Pkt;
void rcPacketDataOpenAdr(struct R2Pkt *b, void *p);
int rcPacketDataCloseAdr(RcefPktCtx *);
void rcPacketDataDraw(RcefPktCtx *);
void rcefColorSendDma(void *, void *);

void *rcefColorDrawBuffered(int prio, void *buf, u32 rgba, u8 alpha_lo, u8 alpha_hi)
{
    RcefPktCtx ctx;
    u32 xy[4];
    Qword *p;

    rcPacketDataInit(&ctx);
    rcPacketDataOpenAdr((struct R2Pkt *)&ctx, buf);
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
    p->ul64[0] = g_GsEnvInitPacket.zbuf.ad.data;
    p->ul64[1] = g_GsEnvInitPacket.zbuf.ad.reg;
    p++;
    p->ul64[0] = g_GsEnvInitPacket.test.ad.data;
    p->ul64[1] = g_GsEnvInitPacket.test.ad.reg;
    p++;
    ctx.cur = p;
    rcPacketDataCloseAdr(&ctx);
    op_func_before_ot_set(rcefColorSendDma, (void *)prio, ctx.head, 1);
    return ctx.cur;
}

void rcefColorSendDma(void *priority, void *packet) {
    DmaChannel *temp_16;

    temp_16 = sceDmaGetChan(2);
    FlushCache(0);
    sceDmaSend(temp_16, packet);
    sceDmaSync(temp_16, 0, 0);
}

void rcefColorDrawImmediate(int unused, u32 rgba, u8 alpha_lo, u8 alpha_hi)
{
    RcefPktCtx ctx;
    u32 xy[4];
    Qword *p;

    rcPacketDataInit(&ctx);
    rcPacketDataOpenAdr((struct R2Pkt *)&ctx, g_SgPacketPtr);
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
    p->ul64[0] = g_GsEnvInitPacket.zbuf.ad.data;
    p->ul64[1] = g_GsEnvInitPacket.zbuf.ad.reg;
    p++;
    p->ul64[0] = g_GsEnvInitPacket.test.ad.data;
    p->ul64[1] = g_GsEnvInitPacket.test.ad.reg;
    p++;
    ctx.cur = p;
    rcPacketDataCloseAdr(&ctx);
    rcPacketDataDraw(&ctx);
}


void MsScreenOffset(float a, float b);

void rcefScreenShake(RcefMainCtx *o)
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
        MsScreenOffset(x, y);
        return;
    }
    MsScreenOffset(0.0f, 0.0f);
    o->shake.active = 0;
}

void rcefBlurUpdate(void *p)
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
void rcefDummyLinkRefs(void) {
    rcefTaskWaitCueIdleSeq(0);
    rcefTaskWaitMotionLevelSeq(0);
    func_201E1B0(0, 0, 0, 0);
    func_201E210(0, 0);
    rcefChrAlloc();
}

void *rcefObjNew(void)
{
    void *p = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, sizeof(RcefObj));

    rcefObjInit(p);
    return p;
}

void rcefObjDelete(void *p)
{
    rcefObjFini(p);
    pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, p);
}

void rcefObjInit(void *p)
{
    RcefObj *o = p;

    func_002EF0D0(o, 0, sizeof(*o));
    rcefTaskInit(&o->task);
    o->scale[3] = 0;
    o->particleScale[3] = 0;
    o->task.fnCleanup = rcefObjFini;
    o->task.fnExit = rcefObjProc;
    o->scale[2] = o->scale[1] = o->scale[0] = 1.0f;
    o->particleScale[2] = o->particleScale[1] = o->particleScale[0] = 1.0f;
    o->rgba[2] = o->rgba[1] = o->rgba[0] = 1.0f;
    o->rgba[3] = 1.0f;
    sceVu0UnitMatrix(o->localMatrix);
    sceVu0UnitMatrix(o->worldMatrix);
    sceVu0UnitMatrix(o->parentMatrix);
    rcefParInit(&o->particle);
    rcefAnimeInit(&o->animation);
    rcefModelInit(&o->draw);
}

void rcefObjFini(RcefObj *o) {
    rcefParFini(&o->particle);
    rcefAnimeFini(&o->animation);
    rcefModelFini(&o->draw);
    rcefTaskFini(&o->task);
}

void func_001A0C60(RcefObj *o) {
    o->flagsBC = 1;
}

void rcefObjProc(RcefObj *o) {
    rcefObjCalcLocalMatrix(o);
    rcefObjCalcWorldMatrix(o);
    rcefParProc(&o->particle);
    rcefAnimeProc(&o->animation);
    rcefObjDraw(&o->draw);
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
        VU0_ADD_XYZ_VF31_INPLACE(vel, acc);
    }
    pos = o->pos;
    VU0_ADD_XYZ_VF31_INPLACE(pos, vel);

    {
        float *rot_vel = o->rot_vel;
        rot_acc = o->rot_acc;
        VU0_ADD_XYZ_VF31_INPLACE(rot_vel, rot_acc);
        angles = o->rot;
        VU0_ADD_XYZ_VF31_INPLACE(angles, rot_vel);
    }
    {
        float *scale_vel = o->scale_vel;
        VU0_ADD_XYZ_VF31_INPLACE(scale_vel, o->scale_acc);
        scale = o->scale;
        VU0_ADD_XYZ_VF31_INPLACE(scale, scale_vel);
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
        VU0_SCALE_XYZ_VF31(pRot, angles, k);
    }
    sceVu0UnitMatrix(m0);
    rcMat4fSetScaleVec3f((float *)m0, scale);
    if (o->flagsBC & 0x2000) {
        float neg1 = -1.0f;
        float *m1_2;
        u32 ni;
        sceVu0UnitMatrix(basis.v);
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
        VU0_COPY_VEC_VF31(m1_2, direction.v);
        v1[0] = 0.0f;
        v1[1] = neg1;
        v1[2] = 0.0f;
        v1[3] = 0.0f;
        rcVec3fMul(basis.v[0], direction.v, v1);
        rcVec3fNormalize(&basis.rows[0]);
        rcVec3fMul(basis.v[1], basis.v[0], m1_2);
        rcVec3fNormalize(&basis.rows[1]);
        sceVu0MulMatrix(m0, basis.v, m2);
    }
    if (o->flagsBC & 0x4000) {
        rot[1] = 0.0f;
        rot[0] = 0.0f;
        sceVu0UnitMatrix(m3);
        v2[0] = v2[1] = v2[2] = v2[3] = 0.0f;
        op_rt_m_yxz((float *)m3, (float *)m3, pRot, v2);
        sceVu0MulMatrix(m0, m3, m0);
        sceVu0MulMatrix(m0, D_00313EF0, m0);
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

void rcefObjCalcWorldMatrix(RcefObj *o)
{
    RcefFlagsObj *f = (RcefFlagsObj *)o;

    if (!f->b12 || f->b8) {
        rcefObjCalcParentMatrix(o, o->parentMatrix);
        o->flagsBC |= 0x1000;
    }
    sceVu0MulMatrix(o->worldMatrix, o->parentMatrix, o->localMatrix);
}

extern void rcefGetChrMatrix(int, int, float *);
extern int yiGetMatrixDObj(int, float *);

void rcefObjCalcParentMatrix(RcefObj *o, Vec4 *rows)
{
    RcefVector direction;
    float v1[4];
    float v2[4];

    if ((o->flagsBC & 6) == 0) {
        if (o->parent != 0) {
            sceVu0CopyMatrix(rows, o->parent->worldMatrix);
        } else {
            sceVu0UnitMatrix(rows);
        }
    } else if (o->flagsBC & 2) {
        rcefGetChrMatrix(o->character, o->optPos, (float *)rows);
    } else {
        yiGetMatrixDObj(o->character, (float *)rows);
    }
    if (o->flagsBC & 0x20) {
        float *m2 = (float *)&rows[2];
        VU0_COPY_VEC_VF31(direction.v, m2);
        direction.v[1] = 0.0f;
        rcVec3fNormalize(&direction.vec);
        if (direction.v[0] != 0.0f || direction.v[1] != 0.0f || direction.v[2] != 0.0f) {
            VU0_COPY_VEC_VF31(m2, direction.v);
            v1[0] = 0.0f;
            v1[1] = 1.0f;
            v1[2] = 0.0f;
            v1[3] = 0.0f;
            rcVec3fMul((float *)rows, direction.v, v1);
            rcVec3fMul((float *)&rows[1], (float *)rows, m2);
        } else {
            sceVu0UnitMatrix(rows);
        }
    }
    if (o->flagsBC & 0x10) {
        float *p1 = v1;
        float *m3;
        m3 = (float *)&rows[3];
        VU0_COPY_VEC_VF31(p1, m3);
        v2[0] = v2[1] = v2[2] = v2[3] = 0.0f;
        v2[1] = -Ch_GetRot(rcefGetChrHandle(o->character)) * 651.89862060546875f - 1024.0f;
        sceVu0UnitMatrix(rows);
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

void rcefObjLinkLast(RcefObj *first, RcefObj *sibling);

void rcefObjAddChild(RcefObj *arg0, RcefObj *arg1) {
    RcefObj *temp_4;

    temp_4 = arg0->firstChild;
    if (temp_4 == 0) {
        arg0->firstChild = arg1;
    } else {
        rcefObjLinkLast(temp_4, arg1);
    }
    arg1->parent = arg0;
}

void rcefObjLinkLast(RcefObj *arg0, RcefObj *arg1) {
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

void rcefObjUnlink(RcefObj *o)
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

void rcefObjAttachChr(RcefObj *o, int a, int b) {
    o->character = a;
    o->flagsBC = (o->flagsBC & ~6) | 2;
    o->optPos = b;
}

void rcefObjAttachChrOpt(RcefObj *o, int a, int b) {
    rcefObjAttachChr(o, a, Ch_OptposGetElement(rcefGetChrHandle(a), b, 0));
}

int rcefObjIsParEnd(void *a) {
    RcefObj *o = a;

    return (o->particle.flags & 1) ^ 1;
}

int rcefObjIsAnimeEnd(void *p) {
    RcefObj *o = p;

    return (o->animation.flags & 1) ^ 1;
}

void rcefObjSetMode(RcefObj *o, u32 flags) {
    rcefObjClearMode(o);
    o->flagsBC |= flags;
}

void rcefObjClearMode(RcefObj *o) {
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

void rcefParFini(void *b) {
}

void rcefParSetup(RcefPar *o, FpPdtTbl *tbl, int n, void *a, void *b, void *c) {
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
    DISC_WORD(ShapeAnimation) *tbl;
    struct T6_LtGrp *grp;

    if (o->flags & 1) {
        t = &o->tbl->header;
        pp = &o->part;
        h = g_PppCurrentHeapMgr;
        res = DISC_PTR(struct T6_LtRes, t->res);
        tbl = DISC_PTR(DISC_WORD(ShapeAnimation), t->tbl);
        grp = DISC_PTR(struct T6_LtGrp, t->grp);
        h->res = res;
        h->tbl = tbl;
        h->grp = grp;
        if (!(o->flags & 2)) {
            g_PppCurrentHeapMgr = h;
            _pppStartPart(pp, 0x1000, DISC_PTR(PppPdt, DISC_PTR(DISC_WORD(PppPdt), t->parts)[o->idx]), 1);
            o->flags |= 2;
        }
        pppSetMatrix(pp);
        if (o->mtx != 0) {
            sceVu0CopyMatrix(g_pppWorldMatrix, o->mtx);
        }
        if ((s = o->scale) != 0) {
            g_pppChrScale.x = s[0] * o->sx;
            g_pppChrScale.y = s[1] * o->sy;
            g_pppChrScale.z = s[2] * o->sz;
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
        pp->pose.scale[0] = rcVec3fLength(&g_pppWorldMatrix->basis[0]);
        pp->pose.scale[1] = rcVec3fLength(&g_pppWorldMatrix->basis[1]);
        pp->pose.scale[2] = rcVec3fLength(&g_pppWorldMatrix->basis[2]);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        /* Self-stores of the heap pointer (likely a heap-select macro): reload deletes them, but the %hi base and its
           copy stay allocated across the calls (s4/s8 in the frame). */
        g_PppCurrentHeapMgr = g_PppCurrentHeapMgr;
        if (_pppRunPart(pp, 0x30)) {
            g_PppCurrentHeapMgr = g_PppCurrentHeapMgr;
            _pppAllFreePObject(pp);
            o->flags = 0;
        }
    }
}


void rcefAnimeInit(RcefAnimation *o) {
    func_002EF0D0(o, 0, sizeof(*o));
    o->step = 0x200;
}

void rcefAnimeFini(void *b) {
}

void rcefAnimeStart(RcefAnimation *r, void *mdl, void *mtx, void *col) {
    r->flags = 1;
    r->animation = mdl;
    r->matrix = mtx;
    r->color = col;
    r->draw.matrix = r->transformed;
}

void rcefAnimeProc(void *b) {
    RcefAnimation *o = b;

    if (o->flags & 1) {
        rcefAnimeDraw(o);
        rcefAnimeStep(o);
    }
}

void rcefAnimeDraw(RcefAnimation *o) {
    ShapeAnimation *anim = o->animation;
    ShapeDrawParams *draw = &o->draw;
    ShapeFrame *frame = &anim->frames[o->frame];
    float *matrix = o->transformed;
    float *color;
    int red, green, blue, alpha;

    sceVu0MulMatrix(matrix, g_pppCameraMatrix, o->matrix);
    sceVu0MulMatrix(matrix, g_pppScreenMatrix, matrix);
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
    draw->packet = g_pppPacketPtr;
    g_pppPacketPtr = op_shape_draw(shapePacketAt(anim, frame->offset), draw);
}

void rcefAnimeStep(RcefAnimation *o)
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

void rcefModelInit(RcefDrawObj *b) {
    func_002EF0D0(b, 0, sizeof(*b));
}

void rcefModelFini(void *b)
{
}


void rcefSetupDraw(RcefDrawObj *o, int *mdl, float *mtx, float *col)
{
    OpMdDrawReq *req = &o->draw.request;

    o->flags = 1;
    o->model = mdl;
    o->matrix = mtx;
    o->color = col;
    req->flags = 0x1C;
    req->workBuffer = g_SgPacketPtr;
    /* The EE writes only the low byte of drawId. */
    ((u8 *)&req->drawId)[0] = 0x44;
    req->matrix = o->transformed;
    req->lightColors = g_pppLightColors.vectors;
    req->lightPositions = g_pppLightPositions.vectors;
    req->localMatrix = mtx;
}

void rcefObjDrawModel(RcefDrawObj *effect);
void func_001A1BE8(RcefDrawObj *unused);
void rcefObjDraw(RcefDrawObj *arg0) {
    if (arg0->flags & 1) {
        rcefObjDrawModel(arg0);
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

void rcefObjDrawModel(RcefDrawObj *effect) {
    OpMdDrawReq *request = &effect->draw.request;
    float (*transform)[4] = effect->transformed;
    float *color;
    s32 r, g, b, a;

    sceVu0MulMatrix(transform, g_pppCameraMatrix, effect->matrix);
    sceVu0MulMatrix(transform, g_pppScreenMatrix, transform);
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
    request->packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw((OmdH *)effect->model, request);
}

void func_001A1BE8(RcefDrawObj *unused)
{
}

void rcefTaskInit(W3Task *t)
{
    func_002EF0D0(t, 0, sizeof(W3Task));
    t->flags |= 1;
    t->fnCleanup = rcefTaskFini;
    t->prio = 0x8000;
}

void rcefTaskFini(W3Task *t)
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

void rcefTaskDestruct(W3Task *t)
{
    if (t->fnCleanup != 0) {
        t->fnCleanup(t);
    }
}

void rcefTaskSetSeq(W3Task *t, W3TaskFn fn)
{
    t->fn[t->sp] = fn;
}

void rcefTaskSetSeqCont(W3Task *t, W3TaskFn fn)
{
    rcefTaskSetSeq(t, fn);
    t->flags |= 2;
}

void rcefTaskCallSeq(W3Task *t, W3TaskFn fn)
{
    if (t->sp < 7) {
        t->sp++;
        t->fn[t->sp] = fn;
    }
}

void rcefTaskCallSeqCont(W3Task *t, W3TaskFn fn)
{
    rcefTaskCallSeq(t, fn);
    t->flags |= 2;
}

void rcefTaskRetSeqCont_Inner(W3Task *t)
{
    if (t->sp > 0) {
        t->sp--;
    }
}

void rcefTaskRetSeqCont(W3Task *t)
{
    rcefTaskRetSeqCont_Inner(t);
    t->flags |= 2;
}

void rcefTaskWait(W3Task *t, int n)
{
    if (n > 0) {
        rcefTaskCallSeq(t, rcefTaskWaitSeq);
        t->frame[t->sp].count = n;
    }
}

void rcefTaskWaitSeq(W3Task *t)
{
    t->frame[t->sp].count--;
    if (t->frame[t->sp].count <= 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskKill(W3Task *t)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    rcefTaskDestruct(t);
    pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, t);
}

void rcefTaskCtrlInit(W3Sched *s)
{
    rcefTaskInit(&s->head);
    rcefTaskInit(&s->tail);
    s->head.next = &s->tail;
    s->tail.prio = 0xFFFF;
    s->head.prio = 0;
    s->tail.prev = &s->head;
    s->i178 = 0;
}

void rcefTaskCtrlFini(W3Sched *s)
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

void rcefTaskCtrlAdd(W3Task *t, W3Task *n) {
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

int rcefTaskCtrlIsEnd(W3Sched *s)
{
    return s->head.next == &s->tail;
}

void rcefTaskWaitCueIdleSeq(W3Task *t)
{
    if (op_et_cue_busy_check(D_00313CB0.eff_id) == 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitMotionLevelSeq(W3Task *t)
{
    if (MsEffectMotionLevel(D_00313CB0.eff_id) != 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitParEndSeq(W3Task *t)
{
    if (rcefObjIsParEnd(t) != 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitAnimeEndSeq(W3Task *t)
{
    if (rcefObjIsAnimeEnd(t) != 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitMotionSeq(W3Task *t)
{
    if (MsEffectCheckMotion(t->frame[t->sp].count) == -1) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitMoveSeq(W3Task *t)
{
    if (MsMoveCheck(t->frame[t->sp].count) == 0) {
        rcefTaskRetSeqCont(t);
    }
}

/* tu_169 0x19fc00-0x1a21e0: low; ~rcef (config/tu_map.tsv) */
/* Core of RCEF, the framework that a group of effect overlays is built on. The overlay starts it with its OEF2
 * archive and particle tables and runs it every frame; when no task is left, the effect is ended. It has a task list
 * with waiting steps, and objects that move, follow a character or map object and draw a particle, a sprite animation
 * or a model. Also here: screen color fade, screen shake and blur. */
#include "ffx/model_draw.h"
#include "ffx/effect_overlay.h"
#include "ffx/particle_step.h"
#include "ffx/dma_channel.h"
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"
#include "ffx/oef2_range.h"
#include "ffx/gs_env.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_image.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_party_stats.h"
#include "ffx/rc_vu0.h"
#include "ffx/shape_animation.h"


int MsGetEff2Chr(int);


void rcefMainInit(RcefMainCtx *o, int effectId, u8 *archive, sptr heapBase, int heapSize,
                  u8 *drawBuffer, int tableCount, T6_PrOps **programs, HeapMgr *env)
{
    int i;

    pppInitEnv(env, 0, (void *)heapBase, heapSize);
    g_PppCurrentHeapMgr = env;
    o->state = 0;
    o->eff_id = effectId;
    o->res = (struct Oef2Hdr *)(archive + 0x10);
    o->drawBuffer = drawBuffer;
    o->heap = env;
    o->par_count = tableCount;
    o->par_tbl = pppMemAlloc(&env->main, &env->sub, tableCount * sizeof(*o->par_tbl));
    rcefTaskCtrlInit(&o->sched);
    if (rcefIsBattle() != 0) {
        s8 *list;

        o->caster = MsGetEff2Chr(effectId);
        list = (s8 *)MsGetTargetSortList(effectId, &o->target_count, 0);
        for (i = 0; i < o->target_count; i++) {
            o->targets[i] = list[i];
        }
    }
    o->frame = 0;
    o->color.blend = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    for (i = 0; i < tableCount; i++) {
        FpPdtTbl *d;

        op_oef2_set2(o->res);
        d = op_oef2_a_get(o->res, OEF2_TABLE_PARTICLES, i);
        o->par_tbl[i] = d;
        o->heap->res = DISC_PTR(struct T6_LtRes, d->header.res);
        o->heap->tbl = DISC_PTR(DISC_WORD(ShapeAnimation), d->header.tbl);
        o->heap->grp = DISC_PTR(struct T6_LtGrp, d->header.grp);
        _pppInitData(&d->header, programs[i]);
    }
    if (FFXIsDebug() != 0 && FFXIsPC() != 0) {
        /* Development overlays publish their resident context at +0x3c. */
        ((BattleEffectOverlay *)BATTLE_EFFECT_OVERLAY_ADDR)->callbacks20[7].debugContext = o;
    }
    op_oef2_tex_clut_cue_multi(o->res, 0, 1000, 2048);
    op_oef2_sound_cue_multi(o->res, 0, 1000, 2048);
}

void rcefMainFini(void *p) {
    RcefMainCtx *o = p;
    HeapMgr *heap;
    void *tables;

    heap = o->heap;
    tables = o->par_tbl;
    g_PppCurrentHeapMgr = heap;
    if (tables != 0) {
        pppMemFree(&heap->main, &heap->sub, tables);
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
extern float g_RcefInvCameraRotMatrix[16];
void MsEffectTerminate(int key);

void rcefScreenShake(RcefMainCtx *o);
void rcefBlurUpdate(void *o);

void rcefMainProcRunAfter(RcefMainCtx *o)
{
    RcefTaskCtrl *sched = &o->sched;

    g_PppCurrentHeapMgr = o->heap;
    MsCopyCameraMatrix(g_pppCameraMatrix);
    MsCopyScreenMatrix(g_pppScreenMatrix);
    sceVu0CopyMatrix(g_RcefInvCameraRotMatrix, g_pppCameraMatrix);
    g_RcefInvCameraRotMatrix[12] = g_RcefInvCameraRotMatrix[13] = g_RcefInvCameraRotMatrix[14] = 0.0f;
    sceVu0InversMatrix(g_RcefInvCameraRotMatrix, g_RcefInvCameraRotMatrix);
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

void rcefParSetup(RcefPar *o, FpPdtTbl *tbl, int index, void *matrix, void *scale, void *rgba);
void rcefAnimeStart(RcefAnimation *r, void *mdl, void *mtx, void *col);
void rcefSetupDraw(RcefDrawObj *o, int *mdl, float *mtx, float *col);

void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *obj, s32 tableIndex, s32 particleIndex) {
    rcefParSetup(&obj->particle, ctx->par_tbl[tableIndex], particleIndex, &obj->worldMatrix, obj->particleScale, obj->rgba);
}

void rcefObjAnimeStart(RcefMainCtx *ctx, RcefObj *obj, s32 animationIndex) {
    rcefAnimeStart(&obj->animation, op_oef2_a_get(ctx->res, OEF2_TABLE_MODELS, animationIndex),
                   &obj->worldMatrix, obj->rgba);
}

void rcefObjSetupDraw(RcefMainCtx *ctx, RcefObj *obj, s32 modelIndex) {
    rcefSetupDraw(&obj->draw, op_oef2_a_get(ctx->res, OEF2_TABLE_MODELS, modelIndex), obj->worldMatrix.flat, obj->rgba);
}

void rcefObjAttachChr(RcefObj *, s32, s32);

void rcefMainSetPar(RcefMainCtx *ctx, s32 tableIndex, s32 particleIndex, s32 character, s32 element,
                    void *position, void *rotation, void *scale, u32 mode, s32 forceRestart)
{
    RcefObj *obj;

    if (rcefTaskCtrlIsEnd(&ctx->sched) != 0) {
        obj = rcefMainCreateObj(ctx);
    } else {
        obj = (RcefObj *)ctx->sched.head.next;
        if (forceRestart == 0 && rcefObjIsParEnd(obj) == 0) {
            return;
        }
    }
    rcefMainKickPar(ctx, obj, tableIndex, particleIndex);
    rcefObjAttachChr(obj, character, element);
    {
        float *d0 = obj->pos;
        VU0_COPY_VEC_VF31(d0, position);
    }
    {
        float *d1 = obj->rot;
        VU0_COPY_VEC_VF31(d1, rotation);
    }
    {
        float *d2 = obj->scale;
        VU0_COPY_VEC_VF31(d2, scale);
    }
    {
        u32 f = obj->flagsBC & ~RCEF_OBJ_MODE_MASK;
        obj->flagsBC = (f & ~RCEF_OBJ_PARENT_READ) | mode;
    }
}

void rcefWorkSetFromVf00(RcefMainCtx *ctx, const Vec4 *target, s32 duration)
{
    ctx->color.mode = RCEF_COLOR_BUFFERED;
    VU0_STORE_UNIT_W(&ctx->color.start);
    VU0_COPY_VEC_VF31(&ctx->color.end, target);
    ctx->color.duration = duration;
    ctx->color.active = 1;
    ctx->color.elapsed = 0;
    ctx->color.manual = 0;
}

void rcefWorkSet(RcefMainCtx *ctx, const Vec4 *from, const Vec4 *to, s32 duration)
{
    ctx->color.mode = RCEF_COLOR_BUFFERED;
    VU0_COPY_VEC_VF31(&ctx->color.start, from);
    VU0_COPY_VEC_VF31(&ctx->color.end, to);
    ctx->color.active = 1;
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
    rcefColorUpdate(&g_RcefMainCtx);
}

void rcefColorSetManual(int enabled)
{
    g_RcefMainCtx.color.manual = enabled;
    if (enabled != 0) {
        g_RcefMainCtx.color.mode = RCEF_COLOR_IMMEDIATE;
    }
}

void *rcefColorDrawBuffered(void *, void *, u32, u8, u8);
void *op_flash_ot(void *, u32, u8, u8);
void rcefColorDrawImmediate(void *, u32, u8, u8);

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
        Vec4 *end = &ctx->color.end;
        Vec4 *start = &ctx->color.start;
        float t = (float)cur / (float)ctx->color.duration;

        RC_VEC4_SUB(col, end, start);
        RC_VEC4_SCALE_INPLACE(col, t);
        RC_VEC4_ADD_INPLACE(col, start);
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
        case RCEF_COLOR_BUFFERED:
            g_pppPacketPtr = rcefColorDrawBuffered(ctx, g_pppPacketPtr, rgba, ctx->color.blend, ctx->color.fixedAlpha);
            break;
        case RCEF_COLOR_FLASH_OT:
            g_pppPacketPtr = op_flash_ot(g_pppPacketPtr, rgba, ctx->color.blend, ctx->color.fixedAlpha);
            break;
        case RCEF_COLOR_IMMEDIATE:
            rcefColorDrawImmediate(ctx, rgba, ctx->color.blend, ctx->color.fixedAlpha);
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

/* The fade covers a 512 by 416 sprite centred on the GS origin. Its two
 * vertices are PACKED XYZ2, in sixteenths of a pixel. */
typedef union RcefFadeWord {
    GifPacketTag gif;
    GsAdPacket ad;
    struct { u32 blend, fixedAlpha; u64 reg; } alpha;
    struct { u32 x, y, z, pad; } xyz2;
    u_long128 quad;
} RcefFadeWord;

/* Keep the rectangle in the caller's stack frame. EE GCC emits a separate
 * address register for the coordinates when this is an inline function. */
#define RCEF_FADE_PACKET(ctx, color, selectors, fix) { \
    u32 xy[4] __attribute__((aligned(16))); \
    RcefFadeWord *p = (RcefFadeWord *)(ctx).cur; \
    p->gif.tag = SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1); \
    p->gif.registers = GIF_REG_AD; \
    p++; \
    p->ad.data = 0; \
    p->ad.reg = GS_REG_TEST_1; \
    p++; \
    p->ad.data = SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 1); \
    p->ad.reg = GS_REG_ZBUF_1; \
    p++; \
    p->alpha.blend = (selectors); \
    p->alpha.fixedAlpha = (fix); \
    p->alpha.reg = GS_REG_ALPHA_1; \
    p++; \
    p->ad.data = (color); \
    p->ad.reg = GS_REG_RGBAQ; \
    p++; \
    xy[0] = (2048 - 256) << 4; \
    xy[1] = (2048 - 208) << 4; \
    xy[2] = (2048 + 256) << 4; \
    xy[3] = (2048 + 208) << 4; \
    p->gif.tag = SCE_GIF_SET_TAG(1, 0, 1, GS_PRIM_SPRITE | GS_PRIM_BLEND, 0, 2); \
    p->gif.registers = GIF_REGS2(GIF_REG_XYZ2, GIF_REG_XYZ2); \
    p++; \
    p->xyz2.x = xy[0]; \
    p->xyz2.y = xy[1]; \
    p->xyz2.z = 0; \
    p->xyz2.pad = 0; \
    p++; \
    p->xyz2.x = xy[2]; \
    p->xyz2.y = xy[3]; \
    p->xyz2.z = 0; \
    p->xyz2.pad = 0; \
    p++; \
    p->gif.tag = SCE_GIF_SET_TAG(2, 0, 0, 0, 0, 1); \
    p->gif.registers = GIF_REG_AD; \
    p++; \
    p->ad.data = g_GsEnvInitPacket.zbuf.ad.data; \
    p->ad.reg = g_GsEnvInitPacket.zbuf.ad.reg; \
    p++; \
    p->ad.data = g_GsEnvInitPacket.test.ad.data; \
    p->ad.reg = g_GsEnvInitPacket.test.ad.reg; \
    p++; \
    (ctx).cur = (R2Qw *)p; \
}

void rcefColorSendDma(void *, void *);

void *rcefColorDrawBuffered(void *prio, void *buf, u32 rgba, u8 blend, u8 fixedAlpha)
{
    R2Pkt ctx;

    rcPacketDataInit(&ctx);
    rcPacketDataOpenAdr(&ctx, buf);
    RCEF_FADE_PACKET(ctx, rgba, blend, fixedAlpha);
    rcPacketDataCloseAdr(&ctx);
    op_func_before_ot_set(rcefColorSendDma, prio, ctx.base, 1);
    return ctx.cur;
}

void rcefColorSendDma(void *priority, void *packet) {
    DmaChannel *gif;

    gif = sceDmaGetChan(DMA_CHAN_GIF);
    FlushCache(0);
    sceDmaSend(gif, packet);
    sceDmaSync(gif, 0, 0);
}

void rcefColorDrawImmediate(void *unused, u32 rgba, u8 blend, u8 fixedAlpha)
{
    R2Pkt ctx;

    rcPacketDataInit(&ctx);
    rcPacketDataOpenAdr(&ctx, g_SgPacketPtr);
    RCEF_FADE_PACKET(ctx, rgba, blend, fixedAlpha);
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
    /* Odd modes shake horizontally. Modes 3 and up also decay over time. */
    odd = mode & 1;
    idx = (int)(o->shake.phase * 65536.0f / 6.2831854820251465f);
    s = eff_sin_t[((u32)(idx + 0x4000) >> 4) & 0xFFF];
    if (mode >= 3 && o->shake.duration > 0) {
        s *= (float)(o->shake.duration - o->shake.elapsed) / (float)o->shake.duration;
    }
    amp = (float)(o->shake.amplitude + rand() % o->shake.randomRange);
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

    memset(o, 0, sizeof(*o));
    rcefTaskInit(&o->task);
    o->scale[3] = 0;
    o->particleScale[3] = 0;
    o->task.fnCleanup = rcefObjFini;
    o->task.fnExit = rcefObjProc;
    o->scale[2] = o->scale[1] = o->scale[0] = 1.0f;
    o->particleScale[2] = o->particleScale[1] = o->particleScale[0] = 1.0f;
    o->rgba[2] = o->rgba[1] = o->rgba[0] = 1.0f;
    o->rgba[3] = 1.0f;
    sceVu0UnitMatrix(&o->localMatrix);
    sceVu0UnitMatrix(&o->worldMatrix);
    sceVu0UnitMatrix(&o->parentMatrix);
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

void rcefObjResetFlags(RcefObj *o) {
    o->flagsBC = 1;
}

void rcefObjProc(RcefObj *o) {
    rcefObjCalcLocalMatrix(o);
    rcefObjCalcWorldMatrix(o);
    rcefParProc(&o->particle);
    rcefAnimeProc(&o->animation);
    rcefObjDraw(&o->draw);
}

void rcVec3fMul(float *, float *, float *);

void rcefObjCalcLocalMatrix(RcefObj *o)
{
    float *acceleration;
    Matrix4 transform;
    float rot[4];
    Matrix4 basis;
    Matrix4 rotated;
    V2Vec4 direction;
    float down[4];
    Matrix4 roll;
    float origin[4];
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
        acceleration = o->rot_acc;
        VU0_ADD_XYZ_VF31_INPLACE(rot_vel, acceleration);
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
        acceleration = o->rgba_acc;
        RC_VEC4_ADD_INPLACE(rgba_vel, acceleration);
        RC_VEC4_ADD_INPLACE(o->rgba, rgba_vel);
    }
    {
        float k = RC_ANGLE_PER_DEGREE;
        pRot = rot;
        VU0_SCALE_XYZ_VF31(pRot, angles, k);
    }
    sceVu0UnitMatrix(&transform);
    rcMat4fSetScaleVec3f(transform.flat, scale);
    if (o->flagsBC & RCEF_OBJ_FACE_VELOCITY) {
        float neg1 = -1.0f;
        float *zAxis;
        u32 scaleBits;
        sceVu0UnitMatrix(&basis);
        direction.f[0] = direction.f[1] = direction.f[2] = direction.f[3] = 0.0f;
        op_rt_m_yxz(&rotated, &transform, pRot, direction.f);
        rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
        RC_VEC3_SCALE_F(direction.f, vel, neg1, scaleBits);
        rcVec3fNormalize(&direction.vec);
        zAxis = basis.m[2];
        VU0_COPY_VEC_VF31(zAxis, direction.f);
        down[0] = 0.0f;
        down[1] = neg1;
        down[2] = 0.0f;
        down[3] = 0.0f;
        rcVec3fMul(basis.m[0], direction.f, down);
        rcVec3fNormalize(&basis.rows[0]);
        rcVec3fMul(basis.m[1], basis.m[0], zAxis);
        rcVec3fNormalize(&basis.rows[1]);
        sceVu0MulMatrix(&transform, &basis, &rotated);
    }
    if (o->flagsBC & RCEF_OBJ_BILLBOARD) {
        rot[1] = 0.0f;
        rot[0] = 0.0f;
        sceVu0UnitMatrix(&roll);
        origin[0] = origin[1] = origin[2] = origin[3] = 0.0f;
        op_rt_m_yxz(&roll, &roll, pRot, origin);
        sceVu0MulMatrix(&transform, &roll, &transform);
        sceVu0MulMatrix(&transform, g_RcefInvCameraRotMatrix, &transform);
        rot[2] = 0.0f;
    }
    op_rt_m_yxz(&o->localMatrix, &transform, pRot, pos);
}

extern void rcefObjCalcParentMatrix(RcefObj *o, Matrix4 *parent);

void rcefObjCalcWorldMatrix(RcefObj *o)
{
    if (!(o->flagsBC & RCEF_OBJ_PARENT_READ) || (o->flagsBC & RCEF_OBJ_FOLLOW)) {
        rcefObjCalcParentMatrix(o, &o->parentMatrix);
        o->flagsBC |= RCEF_OBJ_PARENT_READ;
    }
    sceVu0MulMatrix(&o->worldMatrix, &o->parentMatrix, &o->localMatrix);
}

extern void rcefGetChrMatrix(int, int, float *);
extern int yiGetMatrixDObj(int, float *);

void rcefObjCalcParentMatrix(RcefObj *o, Matrix4 *parent)
{
    V2Vec4 direction;
    float reference[4];
    float rotation[4];
    Vec4 *rows = parent->rows;

    if ((o->flagsBC & RCEF_OBJ_ATTACH_MASK) == 0) {
        if (o->parent != 0) {
            sceVu0CopyMatrix(parent, &o->parent->worldMatrix);
        } else {
            sceVu0UnitMatrix(parent);
        }
    } else if (o->flagsBC & RCEF_OBJ_ON_CHR) {
        rcefGetChrMatrix(o->character, o->optPos, parent->flat);
    } else {
        yiGetMatrixDObj(o->character, parent->flat);
    }
    if (o->flagsBC & RCEF_OBJ_UPRIGHT) {
        float *zAxis = parent->m[2];
        VU0_COPY_VEC_VF31(direction.f, zAxis);
        direction.f[1] = 0.0f;
        rcVec3fNormalize(&direction.vec);
        if (direction.f[0] != 0.0f || direction.f[1] != 0.0f || direction.f[2] != 0.0f) {
            VU0_COPY_VEC_VF31(zAxis, direction.f);
            reference[0] = 0.0f;
            reference[1] = 1.0f;
            reference[2] = 0.0f;
            reference[3] = 0.0f;
            rcVec3fMul(parent->m[0], direction.f, reference);
            rcVec3fMul(parent->m[1], parent->m[0], zAxis);
        } else {
            sceVu0UnitMatrix(parent);
        }
    }
    if (o->flagsBC & RCEF_OBJ_CHR_YAW) {
        float *position = reference;
        VU0_COPY_VEC_VF31(position, parent->m[3]);
        rotation[0] = rotation[1] = rotation[2] = rotation[3] = 0.0f;
        rotation[1] = -Ch_GetRot(rcefGetChrHandle(o->character)) * RC_ANGLE_PER_RADIAN - RC_QUARTER_TURN;
        sceVu0UnitMatrix(parent);
        op_rt_m_yxz(parent, parent, rotation, position);
    }
    if (o->flagsBC & RCEF_OBJ_WORLD_AXES) {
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
    if (!(o->flagsBC & RCEF_OBJ_KEEP_PARENT_SCALE)) {
        rcVec3fNormalize(&rows[0]);
        rcVec3fNormalize(&rows[1]);
        rcVec3fNormalize(&rows[2]);
    }
}

void rcefObjLinkLast(RcefObj *first, RcefObj *sibling);

void rcefObjAddChild(RcefObj *parent, RcefObj *child) {
    RcefObj *first;

    first = parent->firstChild;
    if (first == 0) {
        parent->firstChild = child;
    } else {
        rcefObjLinkLast(first, child);
    }
    child->parent = parent;
}

void rcefObjLinkLast(RcefObj *first, RcefObj *sibling) {
    RcefObj *next;
    RcefObj *cur;
    RcefObj *last;

    last = first;
    cur = last->nextSibling;
    if (cur != 0) {
        do {
            last = cur;
            next = last->nextSibling;
            cur = next;
        } while (next != 0);
    }
    last->nextSibling = sibling;
    sibling->prevSibling = last;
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

void rcefObjAttachChr(RcefObj *o, int character, int element) {
    o->character = character;
    o->flagsBC = (o->flagsBC & ~RCEF_OBJ_ATTACH_MASK) | RCEF_OBJ_ON_CHR;
    o->optPos = element;
}

void rcefObjAttachChrOpt(RcefObj *o, int character, int optPos) {
    rcefObjAttachChr(o, character, Ch_OptposGetElement(rcefGetChrHandle(character), optPos, 0));
}

int rcefObjIsParEnd(void *node) {
    RcefObj *o = node;

    return (o->particle.flags & RCEF_COMPONENT_ACTIVE) ^ 1;
}

int rcefObjIsAnimeEnd(void *p) {
    RcefObj *o = p;

    return (o->animation.flags & RCEF_COMPONENT_ACTIVE) ^ 1;
}

void rcefObjSetMode(RcefObj *o, u32 flags) {
    rcefObjClearMode(o);
    o->flagsBC |= flags;
}

void rcefObjClearMode(RcefObj *o) {
    o->flagsBC &= ~RCEF_OBJ_MODE_MASK;
}

void rcefParInit(RcefPar *o) {
    memset(o, 0, sizeof(*o));
    o->part.pose.angles[3] = 1;
    o->part.pose.position.w = 1.0f;
    o->sx = 1.0f;
    o->sy = 1.0f;
    o->sz = 1.0f;
    o->wAC = 0;
}

void rcefParFini(void *b) {
}

void rcefParSetup(RcefPar *o, FpPdtTbl *tbl, int index, void *matrix, void *scale, void *rgba) {
    o->flags = RCEF_COMPONENT_ACTIVE;
    o->tbl = tbl;
    o->idx = index;
    o->part.pose.scale[0] = o->part.pose.scale[1] = o->part.pose.scale[2] = 1.0f;
    o->entry = &tbl->ents[index];
    o->mtx = matrix;
    o->scale = scale;
    o->rgba = rgba;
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

    if (o->flags & RCEF_COMPONENT_ACTIVE) {
        t = &o->tbl->header;
        pp = &o->part;
        h = g_PppCurrentHeapMgr;
        res = DISC_PTR(struct T6_LtRes, t->res);
        tbl = DISC_PTR(DISC_WORD(ShapeAnimation), t->tbl);
        grp = DISC_PTR(struct T6_LtGrp, t->grp);
        h->res = res;
        h->tbl = tbl;
        h->grp = grp;
        if (!(o->flags & RCEF_PARTICLE_STARTED)) {
            g_PppCurrentHeapMgr = h;
            _pppStartPart(pp, 0x1000, DISC_PTR(PppPdt, DISC_PTR(DISC_WORD(PppPdt), t->parts)[o->idx]), 1);
            o->flags |= RCEF_PARTICLE_STARTED;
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
        if (_pppRunPart(pp, PARTICLE_STEP_CALLBACKS)) {
            g_PppCurrentHeapMgr = g_PppCurrentHeapMgr;
            _pppAllFreePObject(pp);
            o->flags = 0;
        }
    }
}


void rcefAnimeInit(RcefAnimation *o) {
    memset(o, 0, sizeof(*o));
    o->step = 0x200;
}

void rcefAnimeFini(void *b) {
}

void rcefAnimeStart(RcefAnimation *r, void *mdl, void *mtx, void *col) {
    r->flags = RCEF_COMPONENT_ACTIVE;
    r->animation = mdl;
    r->matrix = mtx;
    r->color = col;
    r->draw.matrix = r->transformed;
}

void rcefAnimeProc(void *b) {
    RcefAnimation *o = b;

    if (o->flags & RCEF_COMPONENT_ACTIVE) {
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
        SHAPE_RGBA(*draw)[0] = red < 256 ? red : 255;
    } else {
        SHAPE_RGBA(*draw)[0] = 0;
    }
    if (green >= 0) {
        SHAPE_RGBA(*draw)[1] = green < 256 ? green : 255;
    } else {
        SHAPE_RGBA(*draw)[1] = 0;
    }
    if (blue >= 0) {
        SHAPE_RGBA(*draw)[2] = blue < 256 ? blue : 255;
    } else {
        SHAPE_RGBA(*draw)[2] = 0;
    }
    if (alpha >= 0) {
        SHAPE_RGBA(*draw)[3] = alpha < 256 ? alpha : 255;
    } else {
        SHAPE_RGBA(*draw)[3] = 0;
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
            if (frame->flags & SHAPE_FRAME_LOOP) {
                o->frame = 0;
                o->elapsed = 0;
            } else {
                o->frame--;
                o->elapsed = 0;
                o->flags &= ~RCEF_COMPONENT_ACTIVE;
            }
        }
    }
}

void rcefModelInit(RcefDrawObj *b) {
    memset(b, 0, sizeof(*b));
}

void rcefModelFini(void *b)
{
}


void rcefSetupDraw(RcefDrawObj *o, int *mdl, float *mtx, float *col)
{
    OpMdDrawReq *req = &o->draw.request;

    o->flags = RCEF_COMPONENT_ACTIVE;
    o->model = mdl;
    o->matrix = mtx;
    o->color = col;
    req->flags = RCEF_MODEL_FLAGS;
    req->workBuffer = g_SgPacketPtr;
    /* The EE writes only the low byte of alphaBlend. */
    ((u8 *)&req->alphaBlend)[0] = RCEF_ALPHA_SOURCE_OVER;
    req->matrix = o->transformed.m;
    req->lightColors = g_pppLightColors.vectors;
    req->lightPositions = g_pppLightPositions.vectors;
    req->localMatrix = mtx;
}

void rcefObjDrawModel(RcefDrawObj *effect);
void rcefObjDrawStub(RcefDrawObj *unused);
void rcefObjDraw(RcefDrawObj *draw) {
    if (draw->flags & RCEF_COMPONENT_ACTIVE) {
        rcefObjDrawModel(draw);
        rcefObjDrawStub(draw);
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
    float (*transform)[4] = effect->transformed.m;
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

void rcefObjDrawStub(RcefDrawObj *unused)
{
}

void rcefTaskInit(W3Task *t)
{
    memset(t, 0, sizeof(W3Task));
    t->flags |= RCEF_TASK_ACTIVE;
    t->fnCleanup = rcefTaskFini;
    t->prio = 0x8000;
}

void rcefTaskFini(W3Task *t)
{
}

void rcefTaskProc(W3Task *t)
{
    do {
        t->flags &= ~RCEF_TASK_CONTINUE;
        if (t->fn[t->sp] != 0) {
            t->fn[t->sp](t);
        }
    } while (t->flags & RCEF_TASK_CONTINUE);
    if (t->fnExit != 0 && !(t->flags & RCEF_TASK_END)) {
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
    t->flags |= RCEF_TASK_CONTINUE;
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
    t->flags |= RCEF_TASK_CONTINUE;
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
    t->flags |= RCEF_TASK_CONTINUE;
}

void rcefTaskWait(W3Task *t, int frames)
{
    if (frames > 0) {
        rcefTaskCallSeq(t, rcefTaskWaitSeq);
        t->frame[t->sp].count = frames;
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

void rcefTaskCtrlInit(RcefTaskCtrl *s)
{
    rcefTaskInit(&s->head);
    rcefTaskInit(&s->tail);
    s->head.next = &s->tail;
    s->tail.prio = 0xFFFF;
    s->head.prio = 0;
    s->tail.prev = &s->head;
    s->i178 = 0;
}

void rcefTaskCtrlFini(RcefTaskCtrl *s)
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
        if (t->flags & RCEF_TASK_END) {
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

int rcefTaskCtrlIsEnd(RcefTaskCtrl *s)
{
    return s->head.next == &s->tail;
}

void rcefTaskWaitCueIdleSeq(W3Task *t)
{
    if (op_et_cue_busy_check(g_RcefMainCtx.eff_id) == 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitMotionLevelSeq(W3Task *t)
{
    if (MsEffectMotionLevel(g_RcefMainCtx.eff_id) != 0) {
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

#ifndef FFX_PARTIAL_EE
/* rcefMainInit fills the resident effect context. Overlays also address
 * individual members of its scheduler, target list and screen effects. */
RcefMainCtx g_RcefMainCtx PAL_DATA("rcef_main_ctx") = { 0 };

/* rcefMainProcRunAfter removes translation before inverting this matrix. */
float g_RcefInvCameraRotMatrix[16] PAL_DATA("rcef_inv_camera_rot") = { 0 };
#endif

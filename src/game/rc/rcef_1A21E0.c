/* tu_170 0x1a21e0-0x1a43b0: low; ~rcef (config/tu_map.tsv) */
/* Helper functions for the battle effects built on the rcef module; many effect overlays call them. They find
 * characters and read their position, direction and element matrices, list the targets of an effect, change palettes,
 * and start screen color, shake and blur. They also play the sounds and vibration of the effect's resource file. The
 * first functions are waiting steps for rcef tasks. */
#include "common.h"
#include "ffx/oef2_sound.h"
#include "ffx/model_draw.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/rc_vu0.h"

Chr *Ch_HandleGetNext(void);

/* character, battle and oef2 entry points used by the effect script commands below */
void MsEffectReady(int id, int flag);
void MsSetMove(int id, int mode, int target, float speed, int frames, int d0, int d1,
               float offset, float scale, float z, float accel);
int MsSetChrPos(int id, float *pos);
struct Oef2Hdr;
void *op_oef2_a_get(struct Oef2Hdr *base, int b, int c);
extern s32 g_RcefMainCaster;

void rcefTaskWaitOnlyTaskSeq(W3Task *t)
{
    if (g_RcefTaskSched.head.next == t && g_RcefTaskSched.tail.prev == g_RcefTaskSched.head.next) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitColorSeq(W3Task *t)
{
    if (g_RcefMainColorActive == 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitShakeSeq(W3Task *t)
{
    if (g_RcefMainShakeActive == 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitBlurSeq(W3Task *t)
{
    if (g_RcefMainBlurActive == 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitMotionFrameStopSeq(W3Task *t)
{
    int id;
    Chr *obj;
    int want;

    id = t->frame[t->sp].count;
    obj = rcefGetChrHandle(id);
    want = t->frame[t->sp].arg1;
    if ((Ch_MotionGetFrame(obj) >> 8) == want) {
        MsEffectSetSpeed(id, 0);
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitEffectFlagSeq(W3Task *t)
{
    if (AtelGetEffectFlag(t->frame[t->sp].count) != 0) {
        rcefTaskRetSeqCont(t);
    }
}

void rcefTaskWaitSoundCueSeq(W3Task *t)
{
    if (op_oef2_sound_cue_check(0x800) == 0) {
        rcefTaskRetSeqCont(t);
    }
}

void *rcefChrAlloc(void)
{
    void *obj;

    obj = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, 0x100);
    rcefChrInit(obj);
    return obj;
}

void rcefChrDelete(void *obj)
{
    rcefChrFini(obj);
    pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, obj);
}

typedef struct RcefObj100 {
    s32 w00;
    Chr *chr;
    MdcHdr *buf;
    u8 pad0C[4];
    OpMdDrawBlock draw;
    float m80[16];
    float mC0[16];
} RcefObj100;

void rcefChrInit(void *arg0)
{
    RcefObj100 *obj = arg0;
    OpMdDrawReq *sub = &obj->draw.request;

    obj->w00 = 0;
    obj->chr = 0;
    obj->buf = 0;
    memset(&obj->draw, 0, sizeof(obj->draw));
    sub->flags = 0x1C;
    sub->workBuffer = g_SgPacketPtr;
    *(u8 *)&sub->drawId = 0x44;
    sub->color.channel[3] = 0x80;
    sub->color.channel[2] = 0x80;
    sub->color.channel[1] = 0x80;
    sub->color.channel[0] = 0x80;
    sub->matrix = obj->m80;
    sub->lightColors = Sg_GetLightColorMatrix();
    sub->lightPositions = Sg_GetLightDirMatrix();
    sub->localMatrix = obj->mC0;
    sub->lightLevel = 0x80;
    sub->baseLevel = 0x80;
    sceVu0UnitMatrix(obj->m80);
    sceVu0UnitMatrix(obj->mC0);
}

void rcefChrFini(void *arg0) {
    RcefObj100 *obj = arg0;
    void *buf;

    Ch_TextureSetImageBase(obj->chr, -1, -1);
    Ch_TextureSetClutBase(obj->chr, -1, -1);
    Ch_DrawEnEffect(obj->chr, 0);
    buf = obj->buf;
    if (buf != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, buf);
        obj->buf = 0;
    }
}

int op_mdc_size_get(Chr *chr, int b, int c);

void rcefChrNew(RcefObj100 *o, int id, int a2, int a3)
{
    int size;

    o->chr = rcefGetChrHandle(id);
    size = op_mdc_size_get(o->chr, a2, a3);
    o->buf = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, size);
    Ch_TextureSetImageBase(o->chr, -1, 0x3C00);
    Ch_TextureSetClutBase(o->chr, -1, 0x2EE0);
    if (a3 == 0) {
        op_mdc_all_make(o->buf, o->chr, a2, g_SgPacketPtr);
    } else {
        op_mdc_all_make_delhide(o->buf, o->chr, a2, g_SgPacketPtr);
    }
    Ch_GetRootGlobalMatrix(o->chr, o->mC0);
    Ch_DrawEnEffect(o->chr, 1);
}

void rcefChrDraw(RcefObj100 *obj) {
    float *mC0 = obj->mC0;
    float *m80 = obj->m80;

    sceVu0MulMatrix(m80, ms_camera_matrix, mC0);
    sceVu0MulMatrix(m80, g_ScreenMatrix, m80);
    Ch_TextureLoadImage(obj->chr, -1);
    Ch_TextureLoadClut(obj->chr, -1);
    op1_mdc_draw(obj->buf, &obj->draw.request, mC0, 0, 0);
}

typedef struct RcefTarget {
    u16 flags;
    s16 timer;
    s32 id;
    float distance;
    float angle;
    float height;
    u8 pad14[0xC];
    Vec4 direction;
} RcefTarget;

typedef struct RcefTargetGroup {
    RcefTarget slots[16];
    s16 count;
    s16 init_timer;
    float originAngle;
    u8 pad308[8];
    float center[4];
} RcefTargetGroup;

extern RcefTargetGroup g_RcefTargetGroup;
extern s16 g_RcefTargetCount;
extern s16 g_RcefTargetDelay;
extern float g_RcefTargetOriginAngle;
extern float g_RcefTargetCenter[4];

extern float rcefGetChrDir(int id);
extern float rcefDirToAngle(float a);
extern void rcefGetChrPosOpt(int a, int b, float *c);
extern float rcefVecToAngle(Vec4 *v);

void rcefSetTargets(int a, int b, int c, int d)
{
    float v0[4];
    float v1[4];
    int i;
    RcefTarget *slot;
    RcefMainCtx *cb;

    memset(&g_RcefTargetGroup, 0, sizeof(g_RcefTargetGroup));
    cb = &g_RcefMainCtx;
    g_RcefTargetGroup.count = cb->target_count;
    if (g_RcefTargetGroup.count > 16) {
        g_RcefTargetGroup.count = 16;
    }
    g_RcefTargetGroup.originAngle = rcefDirToAngle(rcefGetChrDir(cb->caster));
    {
        s32 main_id = cb->caster;
        if (b != 0) {
            rcefGetChrPosOpt(main_id, a, v0);
        } else {
            rcefGetChrPos(main_id, a, v0);
        }
    }

    slot = g_RcefTargetGroup.slots;
    for (i = 0; i < g_RcefTargetGroup.count; i++, slot++) {
        s32 id = g_RcefMainCtx.targets[i];
        Vec4 *horizontal;
        slot->id = id;
        if (d != 0) {
            rcefGetChrPosOpt(id, c, v1);
        } else {
            rcefGetChrPos(id, c, v1);
        }
        VU0_ADD_XYZ_VF31_INPLACE(g_RcefTargetGroup.center, v1);

        horizontal = &slot->direction;
        RC_VEC3_SUB_SRC_FIRST(horizontal, v1, v0);

        slot->height = slot->direction.y;
        slot->direction.y = slot->direction.w = 0.0f;
        slot->distance = rcVec3fLength(horizontal);
        rcVec3fNormalize(horizontal);
        slot->angle = rcefVecToAngle(horizontal);
    }

    {
        RcefTargetGroup *w = &g_RcefTargetGroup;
        float one = 1.0f;
        float cnt = (float)w->count;
        float *p310 = w->center;
        int ki;
        float inv;
        inv = one / cnt;
        vu0_scale_xyz_vf31(p310, inv);
    }
}
void rcefAngleToDir(Vec4 *out, float a);

void rcefTargetUpdateAngle(float angle)
{
    Vec4 direction;
    int i = 0;
    RcefTarget *slot;
    rcefAngleToDir(&direction, angle);
    slot = g_RcefTargetGroup.slots;
    for (; i < g_RcefTargetGroup.count; i++, slot++) {
        if (!(slot->flags & 1)) {
            double delta = acosf(rcVec3fDot(&direction, &slot->direction));
            if (delta < 0.0) {
                delta = 0.0 - delta;
            }
            if (delta < 0.0872664600610733) {
                slot->flags |= 1;
                slot->timer = g_RcefTargetGroup.init_timer;
            }
        }
        if ((slot->flags & 1) && !(slot->flags & 2)) {
            if (slot->timer == 0 || --slot->timer == 0) {
                slot->flags |= 2;
            }
        }
    }
}

s32 rcefTargetIsDone(s32 index) {
    int ready = g_RcefTargetGroup.slots[index].flags & 2;
    return ready != 0;
}

void rcefTargetClear(int i)
{
    g_RcefTargetGroup.slots[i].flags = 0;
}

int rcefTargetGetCount(void)
{
    return g_RcefTargetCount;
}

void rcefTargetSetDelay(int v)
{
    g_RcefTargetDelay = v;
}

float rcefTargetGetDist(s32 arg0) {
    RcefTarget *base = g_RcefTargetGroup.slots;
    return base[arg0].distance;
}

float rcefTargetGetOriginAngle(void)
{
    return g_RcefTargetOriginAngle;
}

float rcefTargetGetAngle(s32 arg0) {
    RcefTarget *base = g_RcefTargetGroup.slots;
    return base[arg0].angle;
}

float rcefTargetGetHeight(s32 arg0) {
    RcefTarget *base = g_RcefTargetGroup.slots;
    return base[arg0].height;
}

void rcefGetTargetCenter(float *dst)
{
    VU0_LQC2(31, 0, g_RcefTargetCenter);
    VU0_SQC2_NR(31, 0, dst);
}

int rcefIsBattle(void)
{
    return MsBattleGetStatus() != 0;
}

Chr *rcefGetChrHandle(int a)
{
    if (rcefIsBattle() != 0) {
        return MsGetChrHandle(a);
    }
    return AtelGetCharHandleFromBindPC(a);
}

Chr *rcuiMotionProc(int a0)
{
    Chr *ret = 0;
    Chr *c;

    Ch_HandleRewind();
    while ((c = Ch_HandleGetNext()) != 0) {
        if (Ch_GetId(c) == a0) {
            ret = c;
            break;
        }
    }
    return ret;
}

void rcefEffectReady(s32 arg0) {
    MsEffectReady(g_RcefMainCtx.eff_id, arg0 != 0);
}

void rcefResetCasterMotion(void) {
    MsEffectEndMotion(g_RcefMainCaster, 0);
}

void rcefSetMove(int id, int mode, int target, int frames, int d0, int d1,
                   float speed, float offset, float scale, float z, float accel) {
    MsSetMove(id, mode, target, speed, frames, d0, d1, offset, scale, z, accel);
}

void rcefSetMotion(int id, int b) {
    MsEffectSetMotion(id, b);
}

void rcefResetMotion(s32 arg0) {
    MsEffectEndMotion(arg0, 0);
}

void rcefShuffleTargets(void) {
    RcefMainCtx *ctx = &g_RcefMainCtx;
    s32 count = ctx->target_count;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 j = rand() % (count - i);
        s32 tmp = ctx->targets[i];
        ctx->targets[i] = ctx->targets[j];
        ctx->targets[j] = tmp;
    }
}

void rcefReverseList(void)
{
    RcefMainCtx *ctx = &g_RcefMainCtx;
    int n = ctx->target_count;
    int last = n - 1;
    int half = n / 2;
    int i;
    int j;
    int t1, t2;

    for (i = 0; i < half; i++) {
        j = last - i;
        t1 = ctx->targets[i];
        t2 = ctx->targets[j];
        ctx->targets[i] = t2;
        ctx->targets[j] = t1;
    }
}

void MsSetChrPos_thunk(s32 arg0, float *arg1) {
    MsSetChrPos(arg0, arg1);
}

void rcefSetChrDirTarget2(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    MsSetChrDirTarget(arg0, 2, 0, arg1, arg2, arg3);
}

void rcefSetChrDirTarget(s32 arg0, s32 arg1, s32 arg2) {
    MsSetChrDirTarget(arg0, 1, 0, 0, arg1, arg2);
}

void rcefBindEffDrawOn(Chr *arg0) {
    op_et_bindeff_draw_on(arg0);
}

void rcefBindEffDrawOff(Chr *arg0) {
    op_et_bindeff_draw_off(arg0);
}

void rcefScaleMatrix100(float *matrix)
{
    float scale = 100.0f;

    RC_VEC3_SCALE_INPLACE(matrix, scale);
    RC_VEC3_SCALE_INPLACE(matrix + 4, scale);
    RC_VEC3_SCALE_INPLACE(matrix + 8, scale);
}

void rcefScaleMatrix001(float *matrix)
{
    float scale = 0.01f;

    RC_VEC3_SCALE_INPLACE(matrix, scale);
    RC_VEC3_SCALE_INPLACE(matrix + 4, scale);
    RC_VEC3_SCALE_INPLACE(matrix + 8, scale);
}

void rcMat4fSetScale001(float *p) {
    sceVu0UnitMatrix(p);
    p[10] = 0.01f;
    p[5] = 0.01f;
    p[0] = 0.01f;
}

void rcMat4fSetScale0001(float *p) {
    sceVu0UnitMatrix(p);
    p[10] = 0.001f;
    p[5] = 0.001f;
    p[0] = 0.001f;
}

void rcefVecToField(float *v)
{
    float k = -651.89862f; /* 0xC422F983 */
    int ki;

    vu0_scale_xyz_vf31(v, k);
    k = 1024.0f;
    v[1] -= k;
}

void rcefGetChrMatrix(int a, int b, float *c) {
    Ch_ElemGetMatrix(rcefGetChrHandle(a), b, c);
    rcefScaleMatrix100(c);
}

void rcefGetChrMatrixY0(int a, int b, float *c) {
    rcefGetChrMatrix(a, b, c);
    c[13] = 0;
}

void rcefGetChrMatrixOpt(int a, int b, float *c) {
    rcefGetChrMatrix(a, rcefGetChrElemNo(a, b), c);
}

void rcefGetChrMatrixOptY0(int a, int b, float *c) {
    rcefGetChrMatrixY0(a, rcefGetChrElemNo(a, b), c);
}

void rcefGetChrPos(int a, int b, float *c)
{
    float m[16];

    Ch_ElemGetMatrix(rcefGetChrHandle(a), b, m);
    VU0_COPY_VEC_VF31(c, m + 12);
}

void rcefGetChrElemPos(int a, int b, float *c, float *d)
{
    float m[16];
    float k;
    int ki;

    Ch_ElemGetMatrix(rcefGetChrHandle(a), b, m);
    k = 1000.0f;
    vu0_scale_xyz_vf31(c, k);
    c[3] = 1.0f;
    sceVu0ApplyMatrix(d, m, c);
}

void rcefGetChrPosY0(int a, int b, float *c)
{
    rcefGetChrPos(a, b, c);
    c[1] = 0;
}

void rcefGetChrPosOpt(int a, int b, float *c) {
    rcefGetChrPos(a, rcefGetChrElemNo(a, b), c);
}

void rcefGetChrPosOptY0(int a, int b, float *c) {
    rcefGetChrPosY0(a, rcefGetChrElemNo(a, b), c);
}

int rcefGetChrElemNo(int a, int b)
{
    return Ch_OptposGetElement(rcefGetChrHandle(a), b, 0);
}

float rcefGetChrFixHeight(int a)
{
    return Ch_GetFixHeight(rcefGetChrHandle(a));
}

float rcefGetChrEyeHeight(int a)
{
    float v0[4];
    float v1[4];
    Chr *c;

    c = rcefGetChrHandle(a);
    Ch_OptposGet(c, 0, v0);
    Ch_OptposGet(c, 2, v1);
    return (v0[1] - v1[1]) * 10.0f;
}

float rcefGetChrWidth(int a)
{
    return Ch_GetThickness(rcefGetChrHandle(a)) * 10.0f;
}

float rcefGetChrWidthBtl(int a)
{
    return Ch_GetThicknessBtl(rcefGetChrHandle(a)) * 10.0f;
}

int MsSetChrDirF(int id, float v);
void rcefSetChrDirAngle(s32 arg0, float fparg0) {
    MsSetChrDirF(arg0, rcefAngleWrap(fparg0));
}

float rcefGetChrDir(int id) {
    float v = 0.0f;

    MsGetChrDir(id, &v);
    v = rcefAngleWrap(v);
    return v;
}

double fmod(double, double);

float rcefAngleWrap(float angle) {
    if (angle < 0.0f) {
        angle = (float)((double)6.2831855f - fmod((double)(-angle), (double)6.2831855f));
    } else if (angle > 6.2831855f) {
        angle = (float)fmod((double)angle, (double)6.2831855f);
    }
    return angle;
}

float rcefVecToAngle(Vec4 *v) {
    float r = acosf(-v->z);

    if (v->x > 0.0f) {
        r = 6.2831855f - r;
    }
    return r;
}

void rcefAngleToDir(Vec4 *out, float a) {
    out->x = -sinf(a);
    out->y = 0.0f;
    out->z = -cosf(a);
    out->w = 0.0f;
}

float rcefDirToAngle(float a)
{
    return 4.712389f - a;
}


float rcAngleDiff(float a, float b)
{
    double d = fptodp(a - b);
    float r;

    if (dpcmp(d, 0.0) < 0) {
        d = dpsub(0.0, d);
    }
    r = dptofp(d);
    if (r > 3.1415927f) {
        r = 6.2831855f - r;
    }
    return r;
}

void MsSetChrVisible_thunk(s32 arg0, s32 arg1) {
    MsSetChrVisible(arg0, arg1);
}

void rcefWeaponSetHide(s32 arg0, s32 arg1) {
    Chr *temp_2;

    temp_2 = MsGetWeaponHandle(arg0, 0);
    if (temp_2 != 0) {
        Ch_SetHideEffect(temp_2, arg1 == 0);
    }
}

void rcefWeapon2SetHide(s32 arg0, s32 arg1) {
    Chr *temp_2;

    temp_2 = MsGetWeaponHandle(arg0, 1);
    if (temp_2 != 0) {
        Ch_SetHideEffect(temp_2, arg1 == 0);
    }
}

void rcefRandomDir3D(Vec4 *v)
{
    do {
        v->x = (float)rand() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->y = (float)rand() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->z = (float)rand() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->w = 0.0f;
        rcVec3fNormalize(v);
    } while (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f);
}

void rcRandomDirXZ(Vec4 *v)
{
    do {
        v->x = (float)rand() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->z = (float)rand() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->y = v->w = 0.0f;
        rcVec3fNormalize(v);
    } while (v->x == 0.0f && v->z == 0.0f);
}

float rcefLerp(int mode, float start, float end, float t)
{
    float r;

    end -= start;
    switch (mode) {
    default:
        r = start + end * t;
        break;
    case 1:
        r = (eff_sin_t[((u32)(int)(t * 32768.0f - 16384.0f) >> 4) & 0xFFF] + 1.0f) * 0.5f;
        r = start + end * r;
        break;
    case 2:
        r = eff_sin_t[((u32)(int)(t * 16384.0f) >> 4) & 0xFFF];
        r = start + end * r;
        break;
    }
    return r;
}


void rcefColorSet(u8 r, u8 g, u8 b, u8 a, int frames)
{
    Vec4 c;

    c.x = r;
    c.y = g;
    c.z = b;
    c.w = a;
    rcefWorkSetFromVf00(&g_RcefMainCtx, &c, frames);
}

void rcefColorFade(u8 r0, u8 g0, u8 b0, u8 a0, u8 r1, u8 g1, u8 b1, u8 a1, int frames)
{
    Vec4 c0;
    Vec4 c1;

    c0.x = r0;
    c0.y = g0;
    c0.z = b0;
    c0.w = a0;
    c1.x = r1;
    c1.y = g1;
    c1.z = b1;
    c1.w = a1;
    rcefWorkSet(&g_RcefMainCtx, &c0, &c1, frames);
}

void rcefColorSwap(void) {
    rcefWorkSwap(&g_RcefMainCtx);
}

void rcefSetDamage(s32 arg0, s32 arg1) {
    MsSetDamage(g_RcefMainCtx.eff_id, arg0, arg1);
}

void rcefScreenShakeStart(int a0, int a1, int a2, int a3, float f12)
{
    g_RcefMainCtx.shake.active = 1;
    g_RcefMainCtx.shake.mode = a0;
    g_RcefMainCtx.shake.phaseStep = f12;
    g_RcefMainCtx.shake.duration = a1;
    g_RcefMainCtx.shake.amplitude = a2;
    g_RcefMainCtx.shake.randomRange = a3;
    g_RcefMainCtx.shake.elapsed = 0;
}

void rcefBlurStart(int a0, int a1, int a2)
{
    g_RcefMainCtx.blur.active = 1;
    g_RcefMainCtx.blur.mode = a0;
    g_RcefMainCtx.blur.intensity = a1;
    g_RcefMainCtx.blur.duration = a2;
    g_RcefMainCtx.blur.elapsed = 0;
}

void rcefCreateChrClut(s32 arg0) {
    Ch_ClutCreate(rcefGetChrHandle(arg0));
}


void rcefCalcChrClutAddMul(int id, float *add, float *mul)
{
    int i;
    Chr *chr;
    int count;
    int size;
    u8 *src;
    u8 *dst;
    int j;
    int k;
    int v;

    chr = rcefGetChrHandle(id);
    count = Ch_ClutGetNb(chr);
    for (i = 0; i < count; i++) {
        size = Ch_ClutGetSize(chr, i);
        src = Ch_ClutGetOrgPtr(chr, i);
        dst = Ch_ClutGetPtr(chr, i);
        for (j = 0; j < size; j++, src += 4, dst += 4) {
            for (k = 0; k < 4; k++) {
                v = (src[k] + add[k]) * mul[k];
                if (v >= 0) {
                    dst[k] = v < 0x100 ? v : 0xFF;
                } else {
                    dst[k] = 0;
                }
            }
        }
    }
}

void rcefDisposeChrClut(s32 arg0) {
    Ch_ClutDispose(rcefGetChrHandle(arg0));
}

void rcefSetChrOrgMatrix(s32 arg0, float *matrix) {
    Ch_SetOrgMatrix(rcefGetChrHandle(arg0), matrix);
}

extern float g_RcefChrBaseMatrix[16];
float Ch_GetDataScale(Chr *);
void Ch_GetScale(Chr *, float *, float *, float *);

void rcefSetChrBaseMatrix(s32 id, float *src, float *dst)
{
    float s[3];
    Chr *c;
    float sc;

    c = rcefGetChrHandle(id);
    sc = Ch_GetDataScale(c);
    Ch_GetScale(c, &s[0], &s[1], &s[2]);
    s[0] *= sc;
    s[1] *= sc;
    s[2] *= sc;
    if (dst != 0) {
        sceVu0CopyMatrix(dst, src);
        RC_VEC3_SCALE_INPLACE(dst, s[0]);
        RC_VEC3_SCALE_INPLACE(dst + 4, s[1]);
        RC_VEC3_SCALE_INPLACE(dst + 8, s[2]);
        Ch_SetOrgMatrix(c, dst);
    } else {
        float *d = g_RcefChrBaseMatrix;
        sceVu0CopyMatrix(d, src);
        RC_VEC3_SCALE_INPLACE(d, s[0]);
        RC_VEC3_SCALE_INPLACE(d + 4, s[1]);
        RC_VEC3_SCALE_INPLACE(d + 8, s[2]);
        Ch_SetOrgMatrix(c, d);
    }
}

void rcefResetChrBaseMatrix(s32 arg0) {
    Ch_SetOrgMatrix(rcefGetChrHandle(arg0), 0);
}

extern void rcefVecToField(float *v);
extern void rcMat4fSetScale001(float *m);

void rcefCalcChrRotMatrix(int id, void *dst, float *in)
{
    float a[4];
    float b[4];
    float m[16];

    VU0_COPY_VEC_VF31(a, in);
    rcefVecToField(a);
    MsGetChrPos(id, b);
    rcMat4fSetScale001(m);
    op_rt_m_yxz(dst, m, a, b);
}

extern void rcMat4fSetScale0001(float *m);

void rcefCalcChrElemRotMatrix(int id, int elem, float *dst, float *in)
{
    float v0[4];
    float v1[4];
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    Chr *c;
    float k;
    int ki;
    float *q;
    float *p;

    c = rcefGetChrHandle(id);
    sceVu0UnitMatrix(m3);
    VU0_COPY_VEC_VF31(v0, in);
    rcefVecToField(v0);
    v1[0] = v1[1] = v1[2] = v1[3] = 0.0f;
    op_rt_m_yxz(m0, m3, v0, v1);
    sceVu0UnitMatrix(m1);
    Ch_ElemGetBaseMatrix(c, elem, m3);
    k = -0.001f;
    q = m1 + 12;
    p = 12 + m3;
    RC_VEC3_SCALE_F(q, p, k, ki);
    sceVu0UnitMatrix(m2);
    MsGetChrPos(id, m2 + 12);
    rcMat4fSetScale0001(dst);
    sceVu0MulMatrix(dst, m1, dst);
    sceVu0MulMatrix(dst, m0, dst);
    m1[12] = -m1[12];
    m1[13] = -m1[13];
    m1[14] = -m1[14];
    sceVu0MulMatrix(dst, m1, dst);
    sceVu0MulMatrix(dst, m2, dst);
}

void rcefCalcChrElemRotBaseMatrix(int id, int elem, float *dst, float *in)
{
    float v0[4];
    float v1[4];
    float m0[16];
    float m1[16];
    float m3[16];
    Chr *c = rcefGetChrHandle(id);
    float k;
    int ki;
    float *q;
    float *p;

    sceVu0UnitMatrix(m3);
    VU0_COPY_VEC_VF31(v0, in);
    rcefVecToField(v0);
    v1[0] = v1[1] = v1[2] = v1[3] = 0.0f;
    op_rt_m_yxz(m0, m3, v0, v1);
    sceVu0UnitMatrix(m1);
    Ch_ElemGetBaseMatrix(c, elem, m3);
    k = -0.001f;
    q = m1 + 12;
    p = 12 + m3;
    RC_VEC3_SCALE_F(q, p, k, ki);
    rcMat4fSetScale0001(dst);
    sceVu0MulMatrix(dst, m1, dst);
    sceVu0MulMatrix(dst, m0, dst);
}

void rcefCalcChrElemRotMatrixAng(int id, int elem, float *dst, float *in, float ang)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    float m4[16];
    Chr *c;
    float k;
    int ki;
    float *q;
    float *p;

    c = rcefGetChrHandle(id);
    sceVu0UnitMatrix(m4);
    VU0_COPY_VEC_VF31(v0, in);
    rcefVecToField(v0);
    v2[0] = v2[1] = v2[2] = v2[3] = 0.0f;
    op_rt_m_yxz(m0, m4, v0, v2);
    v0[0] = v0[2] = v0[3] = 0.0f;
    v0[1] = ang;
    rcefVecToField(v0);
    op_rt_m_yxz(m1, m4, v0, v2);
    sceVu0UnitMatrix(m2);
    Ch_ElemGetBaseMatrix(c, elem, m4);
    k = -0.01f;
    q = m2 + 12;
    p = 12 + m4;
    RC_VEC3_SCALE_F(q, p, k, ki);
    sceVu0ApplyMatrix(v1, m1, q);
    VU0_SUB_XYZ_VF31_INPLACE(v1, q);
    sceVu0UnitMatrix(m3);
    MsGetChrPos(id, m3 + 12);
    VU0_SUB_XYZ_VF31_INPLACE(m3 + 12, v1);
    rcMat4fSetScale001(dst);
    sceVu0MulMatrix(dst, m2, dst);
    sceVu0MulMatrix(dst, m0, dst);
    m2[12] = -m2[12];
    m2[13] = -m2[13];
    m2[14] = -m2[14];
    sceVu0MulMatrix(dst, m2, dst);
    sceVu0MulMatrix(dst, m3, dst);
}

void rcefGetChrElemOff(int a, int b, float *out)
{
    float m0[16];
    float m1[16];
    Chr *c;
    int i;

    c = rcefGetChrHandle(a);
    i = rcefGetChrElemNo(a, 0);
    Ch_ElemGetMatrix(c, b, m0);
    Ch_ElemGetMatrix(c, i, m1);
    RC_VEC3_SUB_SRC_FIRST(out, m0 + 12, m1 + 12);
    RC_VEC3_SCALE(out, out, 10.0f);
}

void rcefGetChrElemOffOpt(s32 arg0, s32 arg1, float *out) {
    rcefGetChrElemOff(arg0, rcefGetChrElemNo(arg0, arg1), out);
}

void rcefGetChrFrontVec(int a, Vec4 *out)
{
    float m[16];

    rcefGetChrMatrixOpt(a, 0, m);
    VU0_COPY_VEC_VF31(out, m + 8);
    rcVec3fNormalize(out);
}

void rcefCalcRotMatrix(float *m, float *rot)
{
    float v0[4];
    float v1[4];
    float k;
    int ki;
    float *p;

    sceVu0UnitMatrix(m);
    v0[0] = v0[1] = v0[2] = v0[3] = 0.0f;
    p = v1;
    k = 651.89862060546875f;
    RC_VEC3_SCALE_F(p, rot, k, ki);
    op_rt_m_yxz(m, m, p, v0);
}

void rcefPlaySe(s32 id) {
    Oef2SoundCue *se = op_oef2_a_get(g_RcefMainCtx.res, 6, id);

    op_oef2_sep_number_get(se);
    op_oef2_se_on(se, 0x40, 0x100);
}

void rcefPlayStream(s32 id, s32 cue) {
    op_oef2_stream_cue(op_oef2_a_get(g_RcefMainCtx.res, 6, id), cue, 0x800);
}

void rcefPlaySeIfCueIdle(s32 id) {
    if (op_oef2_sound_cue_check(0x800) == 0) {
        op_oef2_se_on(op_oef2_a_get(g_RcefMainCtx.res, 6, id), 0x40, 0x100);
    }
}

void rcefSetVibrate(s32 id, s32 b) {
    TkSetVibrateStream(7, b, op_oef2_a_get(g_RcefMainCtx.res, 5, id));
}

#ifndef FFX_PARTIAL_EE
/* rcefSetTargets clears the sixteen slots together with the target count,
 * initial delay, angle and center that follow them. */
RcefTargetGroup g_RcefTargetGroup PAL_DATA("rcef_target_group") = { 0 };
#endif

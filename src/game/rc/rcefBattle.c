/* tu_170 0x1a21e0-0x1a43b0: low; ~rcef (config/tu_map.tsv) */
/* Helper functions for the battle effects built on the rcef module; many effect overlays call them. They find
 * characters and read their position, direction and element matrices, list the targets of an effect, change palettes,
 * and start screen color, shake and blur. They also play the sounds and vibration of the effect's resource file. The
 * first functions are waiting steps for rcef tasks. */
#include "common.h"
#include "ffx/oef2.h"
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
void MsSetMove(int id, int mode, int targetId, float initialSpeed, int frames, int accelRatio, int brakeRatio,
               float targetOffset, float offset14C, float heightScale, float verticalAccel);
int MsSetChrPos(int id, float *pos);
extern s32 g_RcefMainCaster;

enum {
    RCEF_CUE_MASK = 0x800, /* matches resources selected by rcefMainInit */
    RCEF_VIBRATE_SLOT = 7,
    RCEF_CHR_IMAGE_BASE = 0x3C00,
    RCEF_CHR_CLUT_BASE = 0x2EE0,
    RCEF_LIGHT_UNITY = 0x80
};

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
    if (op_oef2_sound_cue_check(RCEF_CUE_MASK) == 0) {
        rcefTaskRetSeqCont(t);
    }
}

/* Effect-owned copy of a character's model packets and draw state. */
typedef struct RcefChrDraw {
    s32 w00;
    Chr *chr;
    MdcHdr *models;
    u8 pad0C[4];
    OpMdDrawBlock draw;
    Matrix4 projected;     /* 0x80 */
    Matrix4 root;          /* 0xC0 */
} RcefChrDraw;

void *rcefChrAlloc(void)
{
    void *obj;

    obj = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, sizeof(RcefChrDraw));
    rcefChrInit(obj);
    return obj;
}

void rcefChrDelete(void *obj)
{
    rcefChrFini(obj);
    pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, obj);
}

void rcefChrInit(void *work)
{
    RcefChrDraw *obj = work;
    OpMdDrawReq *sub = &obj->draw.request;

    obj->w00 = 0;
    obj->chr = 0;
    obj->models = 0;
    memset(&obj->draw, 0, sizeof(obj->draw));
    sub->flags = RCEF_MODEL_FLAGS;
    sub->workBuffer = g_SgPacketPtr;
    *(u8 *)&sub->alphaBlend = RCEF_ALPHA_SOURCE_OVER;
    sub->color.channel[3] = RCEF_LIGHT_UNITY;
    sub->color.channel[2] = RCEF_LIGHT_UNITY;
    sub->color.channel[1] = RCEF_LIGHT_UNITY;
    sub->color.channel[0] = RCEF_LIGHT_UNITY;
    sub->matrix = &obj->projected;
    sub->lightColors = Sg_GetLightColorMatrix();
    sub->lightPositions = Sg_GetLightDirMatrix();
    sub->localMatrix = &obj->root;
    sub->lightLevel = RCEF_LIGHT_UNITY;
    sub->baseLevel = RCEF_LIGHT_UNITY;
    sceVu0UnitMatrix(&obj->projected);
    sceVu0UnitMatrix(&obj->root);
}

void rcefChrFini(void *work) {
    RcefChrDraw *obj = work;
    MdcHdr *models;

    Ch_TextureSetImageBase(obj->chr, -1, -1);
    Ch_TextureSetClutBase(obj->chr, -1, -1);
    Ch_DrawEnEffect(obj->chr, 0);
    models = obj->models;
    if (models != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, models);
        obj->models = 0;
    }
}

int op_mdc_size_get(Chr *chr, int mode, int skipHidden);

void rcefChrNew(RcefChrDraw *o, int id, int mode, int skipHidden)
{
    int size;

    o->chr = rcefGetChrHandle(id);
    size = op_mdc_size_get(o->chr, mode, skipHidden);
    o->models = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, size);
    Ch_TextureSetImageBase(o->chr, -1, RCEF_CHR_IMAGE_BASE);
    Ch_TextureSetClutBase(o->chr, -1, RCEF_CHR_CLUT_BASE);
    if (skipHidden == 0) {
        op_mdc_all_make(o->models, o->chr, mode, g_SgPacketPtr);
    } else {
        op_mdc_all_make_delhide(o->models, o->chr, mode, g_SgPacketPtr);
    }
    Ch_GetRootGlobalMatrix(o->chr, o->root.flat);
    Ch_DrawEnEffect(o->chr, 1);
}

void rcefChrDraw(RcefChrDraw *obj) {
    Matrix4 *root = &obj->root;
    Matrix4 *projected = &obj->projected;

    sceVu0MulMatrix(projected, ms_camera_matrix, root);
    sceVu0MulMatrix(projected, g_ScreenMatrix, projected);
    Ch_TextureLoadImage(obj->chr, -1);
    Ch_TextureLoadClut(obj->chr, -1);
    op1_mdc_draw(obj->models, &obj->draw.request, root->flat, 0, 0);
}

enum {
    RCEF_TARGET_SLOTS = 16,
    RCEF_TARGET_ALIGNED = 1,
    RCEF_TARGET_DONE = 2
};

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
    RcefTarget slots[RCEF_TARGET_SLOTS];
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
extern float rcefDirToAngle(float direction);
extern void rcefGetChrPosOpt(int id, int optPos, float *position);
extern float rcefVecToAngle(Vec4 *v);

void rcefSetTargets(int casterAnchor, int casterUseOptPos, int targetAnchor, int targetUseOptPos)
{
    float casterPos[4];
    float targetPos[4];
    int i;
    RcefTarget *slot;
    RcefMainCtx *cb;

    memset(&g_RcefTargetGroup, 0, sizeof(g_RcefTargetGroup));
    cb = &g_RcefMainCtx;
    g_RcefTargetGroup.count = cb->target_count;
    if (g_RcefTargetGroup.count > RCEF_TARGET_SLOTS) {
        g_RcefTargetGroup.count = RCEF_TARGET_SLOTS;
    }
    g_RcefTargetGroup.originAngle = rcefDirToAngle(rcefGetChrDir(cb->caster));
    {
        s32 main_id = cb->caster;
        if (casterUseOptPos != 0) {
            rcefGetChrPosOpt(main_id, casterAnchor, casterPos);
        } else {
            rcefGetChrPos(main_id, casterAnchor, casterPos);
        }
    }

    slot = g_RcefTargetGroup.slots;
    for (i = 0; i < g_RcefTargetGroup.count; i++, slot++) {
        s32 id = g_RcefMainCtx.targets[i];
        Vec4 *horizontal;
        slot->id = id;
        if (targetUseOptPos != 0) {
            rcefGetChrPosOpt(id, targetAnchor, targetPos);
        } else {
            rcefGetChrPos(id, targetAnchor, targetPos);
        }
        VU0_ADD_XYZ_VF31_INPLACE(g_RcefTargetGroup.center, targetPos);

        horizontal = &slot->direction;
        RC_VEC3_SUB_SRC_FIRST(horizontal, targetPos, casterPos);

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
        float *center = w->center;
        float inv;
        inv = one / cnt;
        vu0_scale_xyz_vf31(center, inv);
    }
}
void rcefAngleToDir(Vec4 *out, float angle);

void rcefTargetUpdateAngle(float angle)
{
    Vec4 direction;
    int i = 0;
    RcefTarget *slot;
    rcefAngleToDir(&direction, angle);
    slot = g_RcefTargetGroup.slots;
    for (; i < g_RcefTargetGroup.count; i++, slot++) {
        if (!(slot->flags & RCEF_TARGET_ALIGNED)) {
            double delta = acosf(rcVec3fDot(&direction, &slot->direction));
            if (delta < 0.0) {
                delta = 0.0 - delta;
            }
            /* The first pass within five degrees starts the delay. */
            if (delta < 0.0872664600610733) {
                slot->flags |= RCEF_TARGET_ALIGNED;
                slot->timer = g_RcefTargetGroup.init_timer;
            }
        }
        if ((slot->flags & RCEF_TARGET_ALIGNED) && !(slot->flags & RCEF_TARGET_DONE)) {
            if (slot->timer == 0 || --slot->timer == 0) {
                slot->flags |= RCEF_TARGET_DONE;
            }
        }
    }
}

s32 rcefTargetIsDone(s32 index) {
    int ready = g_RcefTargetGroup.slots[index].flags & RCEF_TARGET_DONE;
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

void rcefTargetSetDelay(int frames)
{
    g_RcefTargetDelay = frames;
}

float rcefTargetGetDist(s32 index) {
    RcefTarget *base = g_RcefTargetGroup.slots;
    return base[index].distance;
}

float rcefTargetGetOriginAngle(void)
{
    return g_RcefTargetOriginAngle;
}

float rcefTargetGetAngle(s32 index) {
    RcefTarget *base = g_RcefTargetGroup.slots;
    return base[index].angle;
}

float rcefTargetGetHeight(s32 index) {
    RcefTarget *base = g_RcefTargetGroup.slots;
    return base[index].height;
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

Chr *rcefGetChrHandle(int id)
{
    if (rcefIsBattle() != 0) {
        return MsGetChrHandle(id);
    }
    return AtelGetCharHandleFromBindPC(id);
}

Chr *rcuiMotionProc(int chrId)
{
    Chr *ret = 0;
    Chr *c;

    Ch_HandleRewind();
    while ((c = Ch_HandleGetNext()) != 0) {
        if (Ch_GetId(c) == chrId) {
            ret = c;
            break;
        }
    }
    return ret;
}

void rcefEffectReady(s32 ready) {
    MsEffectReady(g_RcefMainCtx.eff_id, ready != 0);
}

void rcefResetCasterMotion(void) {
    MsEffectEndMotion(g_RcefMainCaster, 0);
}

void rcefSetMove(int id, int mode, int targetId, int frames, int accelRatio, int brakeRatio,
                 float initialSpeed, float targetOffset, float offset14C, float heightScale, float verticalAccel) {
    MsSetMove(id, mode, targetId, initialSpeed, frames, accelRatio, brakeRatio,
              targetOffset, offset14C, heightScale, verticalAccel);
}

void rcefSetMotion(int id, int motionId) {
    MsEffectSetMotion(id, motionId);
}

void rcefResetMotion(s32 id) {
    MsEffectEndMotion(id, 0);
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
    int frontId, backId;

    for (i = 0; i < half; i++) {
        j = last - i;
        frontId = ctx->targets[i];
        backId = ctx->targets[j];
        ctx->targets[i] = backId;
        ctx->targets[j] = frontId;
    }
}

void MsSetChrPos_thunk(s32 id, float *position) {
    MsSetChrPos(id, position);
}

void rcefSetChrDirTarget2(s32 id, s32 targetId, s32 rampFrames, s32 holdFrames) {
    MsSetChrDirTarget(id, 2, 0, targetId, rampFrames, holdFrames);
}

void rcefSetChrDirTarget(s32 id, s32 rampFrames, s32 holdFrames) {
    MsSetChrDirTarget(id, 1, 0, 0, rampFrames, holdFrames);
}

void rcefBindEffDrawOn(Chr *chr) {
    op_et_bindeff_draw_on(chr);
}

void rcefBindEffDrawOff(Chr *chr) {
    op_et_bindeff_draw_off(chr);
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
    float k = -RC_ANGLE_PER_RADIAN;

    vu0_scale_xyz_vf31(v, k);
    k = RC_QUARTER_TURN;
    v[1] -= k;
}

void rcefGetChrMatrix(int id, int element, float *matrix) {
    Ch_ElemGetMatrix(rcefGetChrHandle(id), element, matrix);
    rcefScaleMatrix100(matrix);
}

void rcefGetChrMatrixY0(int id, int element, float *matrix) {
    rcefGetChrMatrix(id, element, matrix);
    matrix[13] = 0;
}

void rcefGetChrMatrixOpt(int id, int optPos, float *matrix) {
    rcefGetChrMatrix(id, rcefGetChrElemNo(id, optPos), matrix);
}

void rcefGetChrMatrixOptY0(int id, int optPos, float *matrix) {
    rcefGetChrMatrixY0(id, rcefGetChrElemNo(id, optPos), matrix);
}

void rcefGetChrPos(int id, int element, float *position)
{
    Matrix4 matrix;

    Ch_ElemGetMatrix(rcefGetChrHandle(id), element, matrix.flat);
    VU0_COPY_VEC_VF31(position, matrix.m[3]);
}

void rcefGetChrElemPos(int id, int element, float *local, float *world)
{
    Matrix4 matrix;
    float k;

    Ch_ElemGetMatrix(rcefGetChrHandle(id), element, matrix.flat);
    k = 1000.0f;
    vu0_scale_xyz_vf31(local, k);
    local[3] = 1.0f;
    sceVu0ApplyMatrix(world, &matrix, local);
}

void rcefGetChrPosY0(int id, int element, float *position)
{
    rcefGetChrPos(id, element, position);
    position[1] = 0;
}

void rcefGetChrPosOpt(int id, int optPos, float *position) {
    rcefGetChrPos(id, rcefGetChrElemNo(id, optPos), position);
}

void rcefGetChrPosOptY0(int id, int optPos, float *position) {
    rcefGetChrPosY0(id, rcefGetChrElemNo(id, optPos), position);
}

int rcefGetChrElemNo(int id, int optPos)
{
    return Ch_OptposGetElement(rcefGetChrHandle(id), optPos, 0);
}

float rcefGetChrFixHeight(int id)
{
    return Ch_GetFixHeight(rcefGetChrHandle(id));
}

float rcefGetChrEyeHeight(int id)
{
    float eye[4];
    float base[4];
    Chr *c;

    c = rcefGetChrHandle(id);
    Ch_OptposGet(c, 0, eye);
    Ch_OptposGet(c, 2, base);
    return (eye[1] - base[1]) * 10.0f;
}

float rcefGetChrWidth(int id)
{
    return Ch_GetThickness(rcefGetChrHandle(id)) * 10.0f;
}

float rcefGetChrWidthBtl(int id)
{
    return Ch_GetThicknessBtl(rcefGetChrHandle(id)) * 10.0f;
}

int MsSetChrDirF(int id, float v);
void rcefSetChrDirAngle(s32 id, float angle) {
    MsSetChrDirF(id, rcefAngleWrap(angle));
}

float rcefGetChrDir(int id) {
    float v = 0.0f;

    MsGetChrDir(id, &v);
    v = rcefAngleWrap(v);
    return v;
}

double fmod(double, double);

#define RCEF_FULL_TURN_RAD 6.2831855f
#define RCEF_HALF_TURN_RAD 3.1415927f
#define RCEF_THREE_QUARTER_TURN_RAD 4.712389f

float rcefAngleWrap(float angle) {
    if (angle < 0.0f) {
        angle = (float)((double)RCEF_FULL_TURN_RAD - fmod((double)(-angle), (double)RCEF_FULL_TURN_RAD));
    } else if (angle > RCEF_FULL_TURN_RAD) {
        angle = (float)fmod((double)angle, (double)RCEF_FULL_TURN_RAD);
    }
    return angle;
}

float rcefVecToAngle(Vec4 *v) {
    float r = acosf(-v->z);

    if (v->x > 0.0f) {
        r = RCEF_FULL_TURN_RAD - r;
    }
    return r;
}

void rcefAngleToDir(Vec4 *out, float angle) {
    out->x = -sinf(angle);
    out->y = 0.0f;
    out->z = -cosf(angle);
    out->w = 0.0f;
}

float rcefDirToAngle(float direction)
{
    return RCEF_THREE_QUARTER_TURN_RAD - direction;
}


float rcAngleDiff(float a, float b)
{
    double d = fptodp(a - b);
    float r;

    if (dpcmp(d, 0.0) < 0) {
        d = dpsub(0.0, d);
    }
    r = dptofp(d);
    if (r > RCEF_HALF_TURN_RAD) {
        r = RCEF_FULL_TURN_RAD - r;
    }
    return r;
}

void MsSetChrVisible_thunk(s32 id, s32 visible) {
    MsSetChrVisible(id, visible);
}

void rcefWeaponSetHide(s32 id, s32 visible) {
    Chr *weapon;

    weapon = MsGetWeaponHandle(id, 0);
    if (weapon != 0) {
        Ch_SetHideEffect(weapon, visible == 0);
    }
}

void rcefWeapon2SetHide(s32 id, s32 visible) {
    Chr *weapon;

    weapon = MsGetWeaponHandle(id, 1);
    if (weapon != 0) {
        Ch_SetHideEffect(weapon, visible == 0);
    }
}

/* EE rand() returns a 31-bit value. Map each component to [-1, 1]. */
#define RCEF_RANDOM_COMPONENT() ((float)rand() * (1.0f / 2147483648.0f) * 2.0f - 1.0f)

void rcefRandomDir3D(Vec4 *v)
{
    do {
        v->x = RCEF_RANDOM_COMPONENT();
        v->y = RCEF_RANDOM_COMPONENT();
        v->z = RCEF_RANDOM_COMPONENT();
        v->w = 0.0f;
        rcVec3fNormalize(v);
    } while (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f);
}

void rcRandomDirXZ(Vec4 *v)
{
    do {
        v->x = RCEF_RANDOM_COMPONENT();
        v->z = RCEF_RANDOM_COMPONENT();
        v->y = v->w = 0.0f;
        rcVec3fNormalize(v);
    } while (v->x == 0.0f && v->z == 0.0f);
}

/* The sine table has 4096 entries per turn. The interpolator supplies
 * 16-bit phase angles and discards the low four fractional bits. */
static inline float rcefSinPhase(float phase)
{
    return eff_sin_t[((u32)(int)phase >> 4) & 0xFFF];
}

float rcefLerp(int mode, float start, float end, float t)
{
    float r;

    end -= start;
    switch (mode) {
    default:
        r = start + end * t;
        break;
    case 1: /* ease in and out, -90 to +90 degrees */
        r = (rcefSinPhase(t * 32768.0f - 16384.0f) + 1.0f) * 0.5f;
        r = start + end * r;
        break;
    case 2: /* ease out, 0 to +90 degrees */
        r = rcefSinPhase(t * 16384.0f);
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

void rcefColorFade(u8 startR, u8 startG, u8 startB, u8 startA, u8 endR, u8 endG, u8 endB, u8 endA, int frames)
{
    Vec4 start;
    Vec4 end;

    start.x = startR;
    start.y = startG;
    start.z = startB;
    start.w = startA;
    end.x = endR;
    end.y = endG;
    end.z = endB;
    end.w = endA;
    rcefWorkSet(&g_RcefMainCtx, &start, &end, frames);
}

void rcefColorSwap(void) {
    rcefWorkSwap(&g_RcefMainCtx);
}

void rcefSetDamage(s32 targetSelector, s32 flags) {
    MsSetDamage(g_RcefMainCtx.eff_id, targetSelector, flags);
}

void rcefScreenShakeStart(int mode, int duration, int amplitude, int randomRange, float phaseStep)
{
    g_RcefMainCtx.shake.active = 1;
    g_RcefMainCtx.shake.mode = mode;
    g_RcefMainCtx.shake.phaseStep = phaseStep;
    g_RcefMainCtx.shake.duration = duration;
    g_RcefMainCtx.shake.amplitude = amplitude;
    g_RcefMainCtx.shake.randomRange = randomRange;
    g_RcefMainCtx.shake.elapsed = 0;
}

void rcefBlurStart(int mode, int intensity, int duration)
{
    g_RcefMainCtx.blur.active = 1;
    g_RcefMainCtx.blur.mode = mode;
    g_RcefMainCtx.blur.intensity = intensity;
    g_RcefMainCtx.blur.duration = duration;
    g_RcefMainCtx.blur.elapsed = 0;
}

void rcefCreateChrClut(s32 id) {
    Ch_ClutCreate(rcefGetChrHandle(id));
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

void rcefDisposeChrClut(s32 id) {
    Ch_ClutDispose(rcefGetChrHandle(id));
}

void rcefSetChrOrgMatrix(s32 id, float *matrix) {
    Ch_SetOrgMatrix(rcefGetChrHandle(id), matrix);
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

void rcefResetChrBaseMatrix(s32 id) {
    Ch_SetOrgMatrix(rcefGetChrHandle(id), 0);
}

extern void rcefVecToField(float *v);
extern void rcMat4fSetScale001(float *m);

void rcefCalcChrRotMatrix(int id, void *dst, float *rotation)
{
    float angles[4];
    float position[4];
    Matrix4 scale;

    VU0_COPY_VEC_VF31(angles, rotation);
    rcefVecToField(angles);
    MsGetChrPos(id, position);
    rcMat4fSetScale001(scale.flat);
    op_rt_m_yxz(dst, &scale, angles, position);
}

extern void rcMat4fSetScale0001(float *m);

/* Translate the element's pivot to the origin for the rotation, then
 * restore its offset before placing the character in the battle. */
void rcefCalcChrElemRotMatrix(int id, int elem, float *dst, float *rotation)
{
    float angles[4];
    float origin[4];
    Matrix4 rotate;
    Matrix4 pivot;
    Matrix4 position;
    Matrix4 base;
    Chr *c;
    float scale;
    int scaleBits;
    float *offset;
    float *translation;

    c = rcefGetChrHandle(id);
    sceVu0UnitMatrix(&base);
    VU0_COPY_VEC_VF31(angles, rotation);
    rcefVecToField(angles);
    origin[0] = origin[1] = origin[2] = origin[3] = 0.0f;
    op_rt_m_yxz(&rotate, &base, angles, origin);
    sceVu0UnitMatrix(&pivot);
    Ch_ElemGetBaseMatrix(c, elem, base.flat);
    scale = -0.001f;
    offset = pivot.m[3];
    translation = base.m[3];
    RC_VEC3_SCALE_F(offset, translation, scale, scaleBits);
    sceVu0UnitMatrix(&position);
    MsGetChrPos(id, position.m[3]);
    rcMat4fSetScale0001(dst);
    sceVu0MulMatrix(dst, &pivot, dst);
    sceVu0MulMatrix(dst, &rotate, dst);
    pivot.rows[3].x = -pivot.rows[3].x;
    pivot.rows[3].y = -pivot.rows[3].y;
    pivot.rows[3].z = -pivot.rows[3].z;
    sceVu0MulMatrix(dst, &pivot, dst);
    sceVu0MulMatrix(dst, &position, dst);
}

void rcefCalcChrElemRotBaseMatrix(int id, int elem, float *dst, float *rotation)
{
    float angles[4];
    float origin[4];
    Matrix4 rotate;
    Matrix4 pivot;
    Matrix4 base;
    Chr *c = rcefGetChrHandle(id);
    float scale;
    int scaleBits;
    float *offset;
    float *translation;

    sceVu0UnitMatrix(&base);
    VU0_COPY_VEC_VF31(angles, rotation);
    rcefVecToField(angles);
    origin[0] = origin[1] = origin[2] = origin[3] = 0.0f;
    op_rt_m_yxz(&rotate, &base, angles, origin);
    sceVu0UnitMatrix(&pivot);
    Ch_ElemGetBaseMatrix(c, elem, base.flat);
    scale = -0.001f;
    offset = pivot.m[3];
    translation = base.m[3];
    RC_VEC3_SCALE_F(offset, translation, scale, scaleBits);
    rcMat4fSetScale0001(dst);
    sceVu0MulMatrix(dst, &pivot, dst);
    sceVu0MulMatrix(dst, &rotate, dst);
}

void rcefCalcChrElemRotMatrixAng(int id, int elem, float *dst, float *rotation, float yaw)
{
    float angles[4];
    float pivotDelta[4];
    float origin[4];
    Matrix4 rotate;
    Matrix4 heading;
    Matrix4 pivot;
    Matrix4 position;
    Matrix4 base;
    Chr *c;
    float scale;
    int scaleBits;
    float *offset;
    float *translation;

    c = rcefGetChrHandle(id);
    sceVu0UnitMatrix(&base);
    VU0_COPY_VEC_VF31(angles, rotation);
    rcefVecToField(angles);
    origin[0] = origin[1] = origin[2] = origin[3] = 0.0f;
    op_rt_m_yxz(&rotate, &base, angles, origin);
    angles[0] = angles[2] = angles[3] = 0.0f;
    angles[1] = yaw;
    rcefVecToField(angles);
    op_rt_m_yxz(&heading, &base, angles, origin);
    sceVu0UnitMatrix(&pivot);
    Ch_ElemGetBaseMatrix(c, elem, base.flat);
    scale = -0.01f;
    offset = pivot.m[3];
    translation = base.m[3];
    RC_VEC3_SCALE_F(offset, translation, scale, scaleBits);
    sceVu0ApplyMatrix(pivotDelta, &heading, offset);
    VU0_SUB_XYZ_VF31_INPLACE(pivotDelta, offset);
    sceVu0UnitMatrix(&position);
    MsGetChrPos(id, position.m[3]);
    VU0_SUB_XYZ_VF31_INPLACE(position.m[3], pivotDelta);
    rcMat4fSetScale001(dst);
    sceVu0MulMatrix(dst, &pivot, dst);
    sceVu0MulMatrix(dst, &rotate, dst);
    pivot.rows[3].x = -pivot.rows[3].x;
    pivot.rows[3].y = -pivot.rows[3].y;
    pivot.rows[3].z = -pivot.rows[3].z;
    sceVu0MulMatrix(dst, &pivot, dst);
    sceVu0MulMatrix(dst, &position, dst);
}

void rcefGetChrElemOff(int id, int element, float *out)
{
    Matrix4 anchor;
    Matrix4 reference;
    Chr *c;
    int i;

    c = rcefGetChrHandle(id);
    i = rcefGetChrElemNo(id, 0);
    Ch_ElemGetMatrix(c, element, anchor.flat);
    Ch_ElemGetMatrix(c, i, reference.flat);
    RC_VEC3_SUB_SRC_FIRST(out, anchor.m[3], reference.m[3]);
    RC_VEC3_SCALE(out, out, 10.0f);
}

void rcefGetChrElemOffOpt(s32 id, s32 optPos, float *out) {
    rcefGetChrElemOff(id, rcefGetChrElemNo(id, optPos), out);
}

void rcefGetChrFrontVec(int id, Vec4 *out)
{
    Matrix4 matrix;

    rcefGetChrMatrixOpt(id, 0, matrix.flat);
    VU0_COPY_VEC_VF31(out, matrix.m[2]);
    rcVec3fNormalize(out);
}

void rcefCalcRotMatrix(float *m, float *rot)
{
    float origin[4];
    float angles[4];
    float scale;
    int scaleBits;
    float *converted;

    sceVu0UnitMatrix(m);
    origin[0] = origin[1] = origin[2] = origin[3] = 0.0f;
    converted = angles;
    scale = RC_ANGLE_PER_RADIAN;
    RC_VEC3_SCALE_F(converted, rot, scale, scaleBits);
    op_rt_m_yxz(m, m, converted, origin);
}

void rcefPlaySe(s32 id) {
    Oef2SoundCue *se = op_oef2_a_get(g_RcefMainCtx.res, OEF2_TABLE_SOUNDS, id);

    op_oef2_sep_number_get(se);
    op_oef2_se_on(se, CUE_PAN_CENTER, CUE_VOLUME_UNITY);
}

void rcefPlayStream(s32 id, s32 cue) {
    op_oef2_stream_cue(op_oef2_a_get(g_RcefMainCtx.res, OEF2_TABLE_SOUNDS, id), cue, RCEF_CUE_MASK);
}

void rcefPlaySeIfCueIdle(s32 id) {
    if (op_oef2_sound_cue_check(RCEF_CUE_MASK) == 0) {
        op_oef2_se_on(op_oef2_a_get(g_RcefMainCtx.res, OEF2_TABLE_SOUNDS, id), CUE_PAN_CENTER, CUE_VOLUME_UNITY);
    }
}

void rcefSetVibrate(s32 id, s32 effect) {
    TkSetVibrateStream(RCEF_VIBRATE_SLOT, effect, op_oef2_a_get(g_RcefMainCtx.res, OEF2_TABLE_VIBRATIONS, id));
}

#ifndef FFX_PARTIAL_EE
/* rcefSetTargets clears the sixteen slots together with the target count,
 * initial delay, angle and center that follow them. */
RcefTargetGroup g_RcefTargetGroup PAL_DATA("rcef_target_group") = { 0 };
#endif

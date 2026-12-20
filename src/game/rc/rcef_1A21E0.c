/* tu_170 0x1a21e0-0x1a43b0: low; ~rcef (config/tu_map.tsv) */
#include "common.h"
#include "ffx/oef2_sound.h"
#include "ffx/model_draw.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "vu0.h"

Chr *func_00102A60(void);

/* character, battle and oef2 entry points used by the effect script commands below */
void Ch_TextureLoadImage(Chr *chr, int v);
void func_0010D4D8(Chr *chr, int v);
void MsEffectReady(int id, int flag);
void MsSetMove(int id, int mode, int target, float speed, int frames, int d0, int d1,
               float offset, float scale, float z, float accel);
int MsSetChrPos(int id, float *pos);
struct Oef2Hdr;
void *op_oef2_a_get(struct Oef2Hdr *base, int b, int c);
extern s32 D_00313E48;

void func_001A21E0(W3Task *t)
{
    if (D_00313CCC.head.next == t && D_00313CCC.tail.prev == D_00313CCC.head.next) {
        func_001A1DC0(t);
    }
}

void func_001A2210(W3Task *t)
{
    if (D_00313EAC == 0) {
        func_001A1DC0(t);
    }
}

void func_001A2230(W3Task *t)
{
    if (D_00313ED0 == 0) {
        func_001A1DC0(t);
    }
}

void func_001A2250(W3Task *t)
{
    if (D_00313EE4 == 0) {
        func_001A1DC0(t);
    }
}

void func_001A2270(W3Task *t)
{
    int id;
    Chr *obj;
    int want;

    id = t->frame[t->sp].count;
    obj = rcefGetChrHandle(id);
    want = t->frame[t->sp].arg1;
    if ((func_00111B50(obj) >> 8) == want) {
        MsEffectSetSpeed(id, 0);
        func_001A1DC0(t);
    }
}

void func_001A2300(W3Task *t)
{
    if (func_0014AA50(t->frame[t->sp].count) != 0) {
        func_001A1DC0(t);
    }
}

void func_001A2348(W3Task *t)
{
    if (op_oef2_sound_cue_check(0x800) == 0) {
        func_001A1DC0(t);
    }
}

void *func_001A2388(void)
{
    void *obj;

    obj = pppMemAlloc(&D_006A3924->main, &D_006A3924->sub, 0x100);
    func_001A2400(obj);
    return obj;
}

void func_001A23C8(void *obj)
{
    func_001A24C8(obj);
    func_00267028(&D_006A3924->main, &D_006A3924->sub, obj);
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

void func_001A2400(void *arg0)
{
    RcefObj100 *obj = arg0;
    OpMdDrawReq *sub = &obj->draw.request;

    obj->w00 = 0;
    obj->chr = 0;
    obj->buf = 0;
    func_002EF0D0(&obj->draw, 0, sizeof(obj->draw));
    sub->flags = 0x1C;
    sub->workBuffer = D_00303550;
    *(u8 *)&sub->drawId = 0x44;
    sub->color.channel[3] = 0x80;
    sub->color.channel[2] = 0x80;
    sub->color.channel[1] = 0x80;
    sub->color.channel[0] = 0x80;
    sub->matrix = obj->m80;
    sub->lightColors = (Vec4 *)func_00106460();
    sub->lightPositions = (Vec4 *)func_00106470();
    sub->localMatrix = obj->mC0;
    sub->lightLevel = 0x80;
    sub->baseLevel = 0x80;
    func_002DD128(obj->m80);
    func_002DD128(obj->mC0);
}

void func_001A24C8(void *arg0) {
    RcefObj100 *obj = arg0;
    void *buf;

    Ch_TextureSetImageBase(obj->chr, -1, -1);
    Ch_TextureSetClutBase(obj->chr, -1, -1);
    Ch_DrawEnEffect(obj->chr, 0);
    buf = obj->buf;
    if (buf != 0) {
        func_00267028(&D_006A3924->main, &D_006A3924->sub, buf);
        obj->buf = 0;
    }
}

int func_002A7120(int a, int b, int c);

void func_001A2530(RcefObj100 *o, int id, int a2, int a3)
{
    int size;

    o->chr = rcefGetChrHandle(id);
    size = func_002A7120((int)o->chr, a2, a3);
    o->buf = pppMemAlloc(&D_006A3924->main, &D_006A3924->sub, size);
    Ch_TextureSetImageBase(o->chr, -1, 0x3C00);
    Ch_TextureSetClutBase(o->chr, -1, 0x2EE0);
    if (a3 == 0) {
        func_002A72F8(o->buf, o->chr, a2, D_00303550);
    } else {
        func_002A7308(o->buf, o->chr, a2, D_00303550);
    }
    Ch_GetRootGlobalMatrix(o->chr, o->mC0);
    Ch_DrawEnEffect(o->chr, 1);
}

void func_001A2608(RcefObj100 *obj) {
    float *mC0 = obj->mC0;
    float *m80 = obj->m80;

    func_002DCE38(m80, D_003142A0, mC0);
    func_002DCE38(m80, D_00314260, m80);
    Ch_TextureLoadImage(obj->chr, -1);
    func_0010D4D8(obj->chr, -1);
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

extern RcefTargetGroup D_00313F30;
extern s16 D_00314230;
extern s16 D_00314232;
extern float D_00314234;
extern float D_00314240[4];

extern float func_001A31D0(int id);
extern float func_001A3348(float a);
extern void func_001A3000(int a, int b, float *c);
extern float func_001A32A0(Vec4 *v);

void func_001A2698(int a, int b, int c, int d)
{
    float v0[4];
    float v1[4];
    int i;
    RcefTarget *slot;
    RcefMainCtx *cb;

    func_002EF0D0(&D_00313F30, 0, sizeof(D_00313F30));
    cb = &D_00313CB0;
    D_00313F30.count = cb->target_count;
    if (D_00313F30.count > 16) {
        D_00313F30.count = 16;
    }
    D_00313F30.originAngle = func_001A3348(func_001A31D0(cb->caster));
    {
        s32 main_id = cb->caster;
        if (b != 0) {
            func_001A3000(main_id, a, v0);
        } else {
            func_001A2F00(main_id, a, v0);
        }
    }

    slot = D_00313F30.slots;
    for (i = 0; i < D_00313F30.count; i++, slot++) {
        s32 id = D_00313CB0.targets[i];
        Vec4 *horizontal;
        slot->id = id;
        if (d != 0) {
            func_001A3000(id, c, v1);
        } else {
            func_001A2F00(id, c, v1);
        }
        VU0_ADD_XYZ_VF31_INPLACE(D_00313F30.center, v1);

        horizontal = &slot->direction;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vsub.xyz $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%2)"
                         :
                         : "r"(v1), "r"(v0), "r"(horizontal)
                         : "memory");

        slot->height = slot->direction.y;
        slot->direction.y = slot->direction.w = 0.0f;
        slot->distance = rcVec3fLength(horizontal);
        rcVec3fNormalize(horizontal);
        slot->angle = func_001A32A0(horizontal);
    }

    {
        RcefTargetGroup *w = &D_00313F30;
        float one = 1.0f;
        float cnt = (float)w->count;
        float *p310 = w->center;
        int ki;
        float inv;
        inv = one / cnt;
        __asm__ volatile("mfc1     %0, %1\n"
                         "lqc2     $vf31, 0(%2)\n"
                         "qmtc2.ni %0, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%2)"
                         : "=&r"(ki)
                         : "f"(inv), "r"(p310)
                         : "memory");
    }
}
void func_001A32F8(Vec4 *out, float a);

void func_001A2880(float angle)
{
    Vec4 direction;
    int i = 0;
    RcefTarget *slot;
    func_001A32F8(&direction, angle);
    slot = D_00313F30.slots;
    for (; i < D_00313F30.count; i++, slot++) {
        if (!(slot->flags & 1)) {
            double delta = func_002E93A0(func_0018F0E8(&direction, &slot->direction));
            if (delta < 0.0) {
                delta = 0.0 - delta;
            }
            if (delta < 0.0872664600610733) {
                slot->flags |= 1;
                slot->timer = D_00313F30.init_timer;
            }
        }
        if ((slot->flags & 1) && !(slot->flags & 2)) {
            if (slot->timer == 0 || --slot->timer == 0) {
                slot->flags |= 2;
            }
        }
    }
}

s32 func_001A29A0(s32 index) {
    int ready = D_00313F30.slots[index].flags & 2;
    return ready != 0;
}

void func_001A29C8(int i)
{
    D_00313F30.slots[i].flags = 0;
}

int func_001A29E8(void)
{
    return D_00314230;
}

void func_001A29F8(int v)
{
    D_00314232 = v;
}

float func_001A2A08(s32 arg0) {
    RcefTarget *base = D_00313F30.slots;
    return base[arg0].distance;
}

float func_001A2A28(void)
{
    return D_00314234;
}

float func_001A2A38(s32 arg0) {
    RcefTarget *base = D_00313F30.slots;
    return base[arg0].angle;
}

float func_001A2A58(s32 arg0) {
    RcefTarget *base = D_00313F30.slots;
    return base[arg0].height;
}

void func_001A2A78(float *dst)
{
    /* DEBT(ORDER): delay slot of jr $ra */
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)\n"
                     "nop"
                     :
                     : "r"(D_00314240), "r"(dst)
                     : "memory");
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
    return func_0013B0F8(a);
}

Chr *rcuiMotionProc(int a0)
{
    Chr *ret = 0;
    Chr *c;

    Ch_HandleRewind();
    while ((c = func_00102A60()) != 0) {
        if (func_00102A48(c) == a0) {
            ret = c;
            break;
        }
    }
    return ret;
}

void func_001A2B58(s32 arg0) {
    MsEffectReady(D_00313CB0.eff_id, arg0 != 0);
}

void func_001A2B68(void) {
    MsEffectEndMotion(D_00313E48, 0);
}

void func_001A2B78(int id, int mode, int target, int frames, int d0, int d1,
                   float speed, float offset, float scale, float z, float accel) {
    MsSetMove(id, mode, target, speed, frames, d0, d1, offset, scale, z, accel);
}

void func_001A2B80(int id, int b) {
    func_001CE050(id, b);
}

void func_001A2B88(s32 arg0) {
    MsEffectEndMotion(arg0, 0);
}

void func_001A2B90(void) {
    RcefMainCtx *ctx = &D_00313CB0;
    s32 count = ctx->target_count;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 j = func_002EFD78() % (count - i);
        s32 tmp = ctx->targets[i];
        ctx->targets[i] = ctx->targets[j];
        ctx->targets[j] = tmp;
    }
}

void func_001A2C20(void)
{
    RcefMainCtx *ctx = &D_00313CB0;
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

void func_001A2C80(s32 arg0, float *arg1) {
    MsSetChrPos(arg0, arg1);
}

void func_001A2C88(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    MsSetChrDirTarget(arg0, 2, 0, arg1, arg2, arg3);
}

void func_001A2CA0(s32 arg0, s32 arg1, s32 arg2) {
    MsSetChrDirTarget(arg0, 1, 0, 0, arg1, arg2);
}

void func_001A2CB8(Chr *arg0) {
    func_002994B8(arg0);
}

void func_001A2CC0(Chr *arg0) {
    func_002994D8(arg0);
}

/* scale the xyz of one 16-byte matrix row by the x of $vf30 */
#define RCEF_SCALE_ROW(row, s) \
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"          \
                     "qmtc2.ni %1, $vf30\n"             \
                     "vmulx.xyz $vf31, $vf31, $vf30x\n" \
                     "sqc2     $vf31, 0(%0)"            \
                     :                                  \
                     : "r"(row), "r"(s)                 \
                     : "memory")

void func_001A2CC8(float *matrix)
{
    u32 scale = 0x42C80000; /* 100.0f */

    RCEF_SCALE_ROW(matrix, scale);
    RCEF_SCALE_ROW(matrix + 4, scale);
    RCEF_SCALE_ROW(matrix + 8, scale);
    __asm__ volatile("nop"); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_001A2D10(float *matrix)
{
    float scale = 0.01f;

    __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                     "qmtc2.ni %2, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%0)"
                     :
                     : "r"(matrix), "r"(matrix), "r"(scale)
                     : "memory");
    __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                     "qmtc2.ni %2, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%0)"
                     :
                     : "r"(matrix + 4), "r"(matrix + 4), "r"(scale)
                     : "memory");
    __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                     "qmtc2.ni %2, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%0)"
                     :
                     : "r"(matrix + 8), "r"(matrix + 8), "r"(scale)
                     : "memory");
    __asm__ volatile("nop"); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_001A2D58(float *p) {
    func_002DD128(p);
    p[10] = 0.01f;
    p[5] = 0.01f;
    p[0] = 0.01f;
}

void func_001A2D98(float *p) {
    func_002DD128(p);
    p[10] = 0.001f;
    p[5] = 0.001f;
    p[0] = 0.001f;
}

void func_001A2DD8(float *v)
{
    float k = -651.89862f; /* 0xC422F983 */
    int ki;

    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%2)"
                     : "=&r"(ki)
                     : "f"(k), "r"(v)
                     : "memory");
    k = 1024.0f;
    v[1] -= k;
}

void func_001A2E10(int a, int b, float *c) {
    func_001072F8(rcefGetChrHandle(a), b, c);
    func_001A2CC8(c);
}

void func_001A2E58(int a, int b, float *c) {
    func_001A2E10(a, b, c);
    c[13] = 0;
}

void func_001A2E80(int a, int b, float *c) {
    func_001A2E10(a, func_001A3080(a, b), c);
}

void func_001A2EC0(int a, int b, float *c) {
    func_001A2E58(a, func_001A3080(a, b), c);
}

void func_001A2F00(int a, int b, float *c)
{
    float m[16];

    func_001072F8(rcefGetChrHandle(a), b, m);
    VU0_COPY_VEC_VF31(c, m + 12);
}

void func_001A2F50(int a, int b, float *c, float *d)
{
    float m[16];
    float k;
    int ki;

    func_001072F8(rcefGetChrHandle(a), b, m);
    k = 1000.0f;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%2)"
                     : "=&r"(ki)
                     : "f"(k), "r"(c)
                     : "memory");
    c[3] = 1.0f;
    func_002DCE08(d, m, c);
}

void func_001A2FD8(int a, int b, float *c)
{
    func_001A2F00(a, b, c);
    c[1] = 0;
}

void func_001A3000(int a, int b, float *c) {
    func_001A2F00(a, func_001A3080(a, b), c);
}

void func_001A3040(int a, int b, float *c) {
    func_001A2FD8(a, func_001A3080(a, b), c);
}

int func_001A3080(int a, int b)
{
    return Ch_OptposGetElement(rcefGetChrHandle(a), b, 0);
}

float func_001A30B8(int a)
{
    return Ch_GetFixHeight(rcefGetChrHandle(a));
}

float func_001A30E0(int a)
{
    float v0[4];
    float v1[4];
    Chr *c;

    c = rcefGetChrHandle(a);
    Ch_OptposGet(c, 0, v0);
    Ch_OptposGet(c, 2, v1);
    return (v0[1] - v1[1]) * 10.0f;
}

float func_001A3140(int a)
{
    return func_00110910(rcefGetChrHandle(a)) * 10.0f;
}

float func_001A3170(int a)
{
    return func_001109E0(rcefGetChrHandle(a)) * 10.0f;
}

int MsSetChrDirF(int id, float v);
void func_001A31A0(s32 arg0, float fparg0) {
    MsSetChrDirF(arg0, func_001A3200(fparg0));
}

float func_001A31D0(int id) {
    float v = 0.0f;

    func_001B6E48(id, &v);
    v = func_001A3200(v);
    return v;
}

double func_002E8D40(double, double);

float func_001A3200(float angle) {
    if (angle < 0.0f) {
        angle = (float)((double)6.2831855f - func_002E8D40((double)(-angle), (double)6.2831855f));
    } else if (angle > 6.2831855f) {
        angle = (float)func_002E8D40((double)angle, (double)6.2831855f);
    }
    return angle;
}

float func_001A32A0(Vec4 *v) {
    float r = func_002E93A0(-v->z);

    if (v->x > 0.0f) {
        r = 6.2831855f - r;
    }
    return r;
}

void func_001A32F8(Vec4 *out, float a) {
    out->x = -func_002E89C0(a);
    out->y = 0.0f;
    out->z = -func_002E8648(a);
    out->w = 0.0f;
}

float func_001A3348(float a)
{
    return 4.712389f - a;
}


float func_001A3360(float a, float b)
{
    double d = func_002ED038(a - b);
    float r;

    if (func_002EC198(d, 0.0) < 0) {
        d = func_002EBC08(0.0, d);
    }
    r = func_002EC440(d);
    if (r > 3.1415927f) {
        r = 6.2831855f - r;
    }
    return r;
}

void func_001A33F0(s32 arg0, s32 arg1) {
    MsSetChrVisible(arg0, arg1);
}

void func_001A33F8(s32 arg0, s32 arg1) {
    Chr *temp_2;

    temp_2 = MsGetWeaponHandle(arg0, 0);
    if (temp_2 != 0) {
        func_00110718(temp_2, arg1 == 0);
    }
}

void func_001A3438(s32 arg0, s32 arg1) {
    Chr *temp_2;

    temp_2 = MsGetWeaponHandle(arg0, 1);
    if (temp_2 != 0) {
        func_00110718(temp_2, arg1 == 0);
    }
}

void func_001A3478(Vec4 *v)
{
    do {
        v->x = (float)func_002EFD78() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->y = (float)func_002EFD78() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->z = (float)func_002EFD78() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->w = 0.0f;
        rcVec3fNormalize(v);
    } while (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f);
}

void func_001A3568(Vec4 *v)
{
    do {
        v->x = (float)func_002EFD78() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->z = (float)func_002EFD78() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->y = v->w = 0.0f;
        rcVec3fNormalize(v);
    } while (v->x == 0.0f && v->z == 0.0f);
}

float func_001A3620(int mode, float start, float end, float t)
{
    end -= start;
    switch (mode) {
    case 1:
        /* DEBT(FAKE): register pins steer the product/value temporaries. */
        { register float p __asm__("$f1"); register float v __asm__("$f0"); v = (eff_sin_t[((unsigned int)(int)(t * 32768.0f - 16384.0f) >> 4) & 4095] + 1.0f) * 0.5f; p = end * v; return start + p; }
    case 2:
        return start + end * eff_sin_t[((unsigned int)(int)(t * 16384.0f) >> 4) & 4095];
    default:
        return start + end * t;
    }
}


void func_001A36D8(u8 r, u8 g, u8 b, u8 a, int frames)
{
    Vec4 c;

    c.x = r;
    c.y = g;
    c.z = b;
    c.w = a;
    func_001A01B0(&D_00313CB0, &c, frames);
}

void func_001A3740(u8 r0, u8 g0, u8 b0, u8 a0, u8 r1, u8 g1, u8 b1, u8 a1, int frames)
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
    func_001A01E0(&D_00313CB0, &c0, &c1, frames);
}

void func_001A37F0(void) {
    func_001A0210(&D_00313CB0);
}

void func_001A3800(s32 arg0, s32 arg1) {
    func_001C5E90(D_00313CB0.eff_id, arg0, arg1);
}

void func_001A3818(int a0, int a1, int a2, int a3, float f12)
{
    D_00313CB0.shake.active = 1;
    D_00313CB0.shake.mode = a0;
    D_00313CB0.shake.phaseStep = f12;
    D_00313CB0.shake.duration = a1;
    D_00313CB0.shake.amplitude = a2;
    D_00313CB0.shake.randomRange = a3;
    D_00313CB0.shake.elapsed = 0;
}

void func_001A3848(int a0, int a1, int a2)
{
    D_00313CB0.blur.active = 1;
    D_00313CB0.blur.mode = a0;
    D_00313CB0.blur.intensity = a1;
    D_00313CB0.blur.duration = a2;
    D_00313CB0.blur.elapsed = 0;
}

void func_001A3870(s32 arg0) {
    Ch_ClutCreate(rcefGetChrHandle(arg0));
}


void func_001A3890(int id, float *add, float *mul)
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
    count = func_00117BB8(chr);
    for (i = 0; i < count; i++) {
        size = Ch_ClutGetSize(chr, i);
        src = func_00117C18(chr, i);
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

void func_001A39F0(s32 arg0) {
    Ch_ClutDispose(rcefGetChrHandle(arg0));
}

void func_001A3A10(s32 arg0, float *matrix) {
    Ch_SetOrgMatrix(rcefGetChrHandle(arg0), matrix);
}

extern float D_0065FD80[16];
float func_00110AF0(Chr *);
void func_001107D8(Chr *, float *, float *, float *);

void func_001A3A40(s32 id, float *src, float *dst)
{
    float s[3];
    Chr *c;
    float sc;

    c = rcefGetChrHandle(id);
    sc = func_00110AF0(c);
    func_001107D8(c, &s[0], &s[1], &s[2]);
    s[0] *= sc;
    s[1] *= sc;
    s[2] *= sc;
    if (dst != 0) {
        func_002DD0C0(dst, src);
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(dst), "r"(s[0])
                         : "memory");
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(dst + 4), "r"(s[1])
                         : "memory");
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(dst + 8), "r"(s[2])
                         : "memory");
        Ch_SetOrgMatrix(c, dst);
    } else {
        float *d = D_0065FD80;
        func_002DD0C0(d, src);
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(d), "r"(s[0])
                         : "memory");
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(d + 4), "r"(s[1])
                         : "memory");
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "qmtc2.ni %1, $vf30\n"
                         "vmulx.xyz $vf31, $vf31, $vf30x\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(d + 8), "r"(s[2])
                         : "memory");
        Ch_SetOrgMatrix(c, d);
    }
}

void func_001A3BB0(s32 arg0) {
    Ch_SetOrgMatrix(rcefGetChrHandle(arg0), 0);
}

extern void func_001A2DD8(float *v);
extern void func_001A2D58(float *m);

void func_001A3BD8(int id, void *dst, float *in)
{
    float a[4];
    float b[4];
    float m[16];

    VU0_COPY_VEC_VF31(a, in);
    func_001A2DD8(a);
    func_001B6790(id, b);
    func_001A2D58(m);
    op_rt_m_yxz(dst, m, a, b);
}

extern void func_001A2D98(float *m);

void func_001A3C50(int id, int elem, float *dst, float *in)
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
    func_002DD128(m3);
    VU0_COPY_VEC_VF31(v0, in);
    func_001A2DD8(v0);
    v1[0] = v1[1] = v1[2] = v1[3] = 0.0f;
    op_rt_m_yxz(m0, m3, v0, v1);
    func_002DD128(m1);
    Ch_ElemGetBaseMatrix(c, elem, m3);
    k = -0.001f;
    q = m1 + 12;
    p = 12 + m3;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%3)"
                     : "=&r"(ki)
                     : "f"(k), "r"(p), "r"(q)
                     : "memory");
    func_002DD128(m2);
    func_001B6790(id, m2 + 12);
    func_001A2D98(dst);
    func_002DCE38(dst, m1, dst);
    func_002DCE38(dst, m0, dst);
    m1[12] = -m1[12];
    m1[13] = -m1[13];
    m1[14] = -m1[14];
    func_002DCE38(dst, m1, dst);
    func_002DCE38(dst, m2, dst);
}

void func_001A3DC8(int id, int elem, float *dst, float *in)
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

    func_002DD128(m3);
    VU0_COPY_VEC_VF31(v0, in);
    func_001A2DD8(v0);
    v1[0] = v1[1] = v1[2] = v1[3] = 0.0f;
    op_rt_m_yxz(m0, m3, v0, v1);
    func_002DD128(m1);
    Ch_ElemGetBaseMatrix(c, elem, m3);
    k = -0.001f;
    q = m1 + 12;
    p = 12 + m3;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%3)"
                     : "=&r"(ki)
                     : "f"(k), "r"(p), "r"(q)
                     : "memory");
    func_001A2D98(dst);
    func_002DCE38(dst, m1, dst);
    func_002DCE38(dst, m0, dst);
}

void func_001A3ED8(int id, int elem, float *dst, float *in, float ang)
{
    float *in_r = in;
    float *m0_r;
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
    register float *q __asm__("$16");
    float *p;

    c = rcefGetChrHandle(id);
    func_002DD128(m4);
    VU0_COPY_VEC_VF31(v0, in_r);
    func_001A2DD8(v0);
    v2[0] = v2[1] = v2[2] = v2[3] = 0.0f;
    m0_r = m0;
    op_rt_m_yxz(m0_r, m4, v0, v2);
    v0[0] = v0[2] = v0[3] = 0.0f;
    v0[1] = ang;
    func_001A2DD8(v0);
    op_rt_m_yxz(m1, m4, v0, v2);
    func_002DD128(m2);
    Ch_ElemGetBaseMatrix(c, elem, m4);
    k = -0.01f;
    q = m2 + 12;
    p = 12 + m4;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%3)"
                     : "=&r"(ki)
                     : "f"(k), "r"(p), "r"(q)
                     : "memory");
    func_002DCE08(v1, m1, q);
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "vsub.xyz $vf31, $vf31, $vf30\n"
                     "sqc2     $vf31, 0(%0)"
                     :
                     : "r"(v1), "r"(q)
                     : "memory");
    func_002DD128(m3);
    q = m3 + 12;
    func_001B6790(id, q);
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "vsub.xyz $vf31, $vf31, $vf30\n"
                     "sqc2     $vf31, 0(%0)"
                     :
                     : "r"(q), "r"(v1)
                     : "memory");
    func_001A2D58(dst);
    func_002DCE38(dst, m2, dst);
    func_002DCE38(dst, m0_r, dst);
    m2[12] = -m2[12];
    m2[13] = -m2[13];
    m2[14] = -m2[14];
    func_002DCE38(dst, m2, dst);
    func_002DCE38(dst, m3, dst);
}

void func_001A40E0(int a, int b, float *out)
{
    float m0[16];
    float m1[16];
    Chr *c = rcefGetChrHandle(a); /* DEBT(FAKE): keeps the original callee-saved register order */
    int i;
    float *p;
    float k;
    int ki;

    i = func_001A3080(a, 0);
    func_001072F8(c, b, m0);
    func_001072F8(c, i, m1);
    p = m0 + 12;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "vsub.xyz $vf31, $vf31, $vf30\n"
                     "sqc2     $vf31, 0(%2)"
                     :
                     : "r"(p), "r"((m1 + 12)), "r"(out)
                     : "memory");
    k = 10.0f;
    __asm__ volatile("mfc1 %0, %1" : "=r"(ki) : "f"(k));
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(out) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(ki));
    __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(out) : "memory");
}

void func_001A4190(s32 arg0, s32 arg1, float *out) {
    func_001A40E0(arg0, func_001A3080(arg0, arg1), out);
}

void func_001A41D0(int a, Vec4 *out)
{
    float m[16];

    func_001A2E80(a, 0, m);
    VU0_COPY_VEC_VF31(out, m + 8);
    rcVec3fNormalize(out);
}

void func_001A4210(float *m, float *rot)
{
    float v0[4];
    float v1[4];
    float k;
    int ki;
    float *p;

    func_002DD128(m);
    v0[0] = v0[1] = v0[2] = v0[3] = 0.0f;
    p = v1;
    k = 651.89862060546875f;
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%3)"
                     : "=&r"(ki)
                     : "f"(k), "r"(rot), "r"(p)
                     : "memory");
    op_rt_m_yxz(m, m, p, v0);
}

void func_001A4288(s32 id) {
    Oef2SoundCue *se = op_oef2_a_get(D_00313CB0.res, 6, id);

    func_002943B8(se);
    op_oef2_se_on(se, 0x40, 0x100);
}

void func_001A42D0(s32 id, s32 cue) {
    op_oef2_stream_cue(op_oef2_a_get(D_00313CB0.res, 6, id), cue, 0x800);
}

void func_001A4310(s32 id) {
    if (op_oef2_sound_cue_check(0x800) == 0) {
        op_oef2_se_on(op_oef2_a_get(D_00313CB0.res, 6, id), 0x40, 0x100);
    }
}

void func_001A4370(s32 id, s32 b) {
    func_0014D3F0(7, b, op_oef2_a_get(D_00313CB0.res, 5, id));
}

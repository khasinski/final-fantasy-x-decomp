/* tu_170 0x1a21e0-0x1a43b0: low; ~rcef (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/w3.h"
#include "ffx/u2.h"
#include "ffx/v2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "vu0.h"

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

    obj = pppMemAlloc(D_006A3924, D_006A3924->sub, 0x100);
    func_001A2400(obj);
    return obj;
}

void func_001A23C8(void *obj)
{
    func_001A24C8(obj);
    func_00267028(D_006A3924, D_006A3924->sub, obj);
}

typedef struct RcefSub10 {
    s32 w00;
    s32 w04;
    u8 b08;
    u8 pad09[0xF];
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    void *p20;
    s32 *p24;
    s32 *p28;
    void *p2C;
    u8 pad30[0x1C];
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} RcefSub10;

typedef struct RcefObj100 {
    s32 w00;
    Chr *chr;
    void *buf;
    u8 pad0C[4];
    RcefSub10 sub;
    float m80[16];
    float mC0[16];
} RcefObj100;

void func_001A2400(void *arg0)
{
    RcefObj100 *obj = arg0;
    RcefSub10 *sub = &obj->sub;

    obj->w00 = 0;
    obj->chr = 0;
    obj->buf = 0;
    func_002EF0D0(sub, 0, sizeof(RcefSub10));
    sub->w00 = 0x1C;
    sub->w04 = D_00303550;
    sub->b08 = 0x44;
    sub->b1B = 0x80;
    sub->b1A = 0x80;
    sub->b19 = 0x80;
    sub->b18 = 0x80;
    sub->p20 = obj->m80;
    sub->p24 = func_00106460();
    sub->p28 = func_00106470();
    sub->p2C = obj->mC0;
    sub->b4D = 0x80;
    sub->b4C = 0x80;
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
        func_00267028(D_006A3924, D_006A3924->sub, buf);
        obj->buf = 0;
    }
}

int func_002A7120(Chr *chr, int a, int b);

void func_001A2530(RcefObj100 *o, int id, int a2, int a3)
{
    int size;

    o->chr = rcefGetChrHandle(id);
    size = func_002A7120(o->chr, a2, a3);
    o->buf = pppMemAlloc(D_006A3924, D_006A3924->sub, size);
    Ch_TextureSetImageBase(o->chr, -1, 0x3C00);
    Ch_TextureSetClutBase(o->chr, -1, 0x2EE0);
    if (a3 == 0) {
        func_002A72F8((s32)o->buf, (s32)o->chr, a2, D_00303550); /* DEBT(CAST) */
    } else {
        func_002A7308((s32)o->buf, (s32)o->chr, a2, D_00303550); /* DEBT(CAST) */
    }
    Ch_GetRootGlobalMatrix(o->chr, o->mC0);
    Ch_DrawEnEffect(o->chr, 1);
}

int _m2c_func_001A2608_Ch_TextureLoadImage(Chr *, int) __asm__("Ch_TextureLoadImage");
s32 _m2c_func_001A2608_func_0010D4D8(Chr *, s32) __asm__("func_0010D4D8");
s32 _m2c_func_001A2608_op1_mdc_draw(void *, RcefSub10 *, float *, s32, s32) __asm__("op1_mdc_draw");
void func_001A2608(RcefObj100 *obj) {
    float *mC0 = obj->mC0;
    float *m80 = obj->m80;

    func_002DCE38(m80, D_003142A0, mC0);
    func_002DCE38(m80, D_00314260, m80);
    _m2c_func_001A2608_Ch_TextureLoadImage(obj->chr, -1);
    _m2c_func_001A2608_func_0010D4D8(obj->chr, -1);
    _m2c_func_001A2608_op1_mdc_draw(obj->buf, &obj->sub, mC0, 0, 0);
}

typedef struct RcefSlot30 {
    u16 flags;
    s16 timer;
    s32 id;
    float f08;
    float f0C;
    float f10;
    u8 pad14[0xC];
    float v20[4];
} RcefSlot30;

typedef struct RcefWork3F30 {
    RcefSlot30 slots[16];
    s16 count;
    s16 init_timer;
    float f304;
    u8 pad308[8];
    float v310[4];
} RcefWork3F30;

extern RcefSlot30 D_00313F30[16];
extern RcefWork3F30 D_00313F30_work __asm__("D_00313F30");
extern s16 D_00314230;
extern s16 D_00314232;
extern float D_00314234;
extern float D_00314240[4];

extern float func_001A31D0(int id);
extern float func_001A3348(float a);
extern void func_001A3000(int a, int b, float *c);
extern float func_001A32A0(float *v);

typedef struct RcefCb0 {
    u8 pad0[0x198];
    s32 w198;
    s16 h19C;
    s16 pad19E;
    s32 w1A0[16];
} RcefCb0;

extern RcefCb0 D_00313CB0_cb0 __asm__("D_00313CB0");

void func_001A2698(int a, int b, int c, int d)
{
    float v0[4];
    float v1[4];
    int i;
    RcefSlot30 *slot;
    RcefCb0 *cb;

    func_002EF0D0(&D_00313F30_work, 0, 0x320);
    cb = &D_00313CB0_cb0;
    D_00313F30_work.count = cb->h19C;
    if (D_00313F30_work.count > 16) {
        D_00313F30_work.count = 16;
    }
    D_00313F30_work.f304 = func_001A3348(func_001A31D0(cb->w198));
    {
        s32 main_id = cb->w198;
        if (b != 0) {
            func_001A3000(main_id, a, v0);
        } else {
            func_001A2F00(main_id, a, v0);
        }
    }

    slot = D_00313F30_work.slots;
    for (i = 0; i < D_00313F30_work.count; i++, slot++) {
        s32 id = D_00313CB0_cb0.w1A0[i];
        float *v20;
        slot->id = id;
        if (d != 0) {
            func_001A3000(id, c, v1);
        } else {
            func_001A2F00(id, c, v1);
        }
        VU0_LQC2(31, 0, D_00313F30_work.v310);
        VU0_LQC2(30, 0, v1);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, D_00313F30_work.v310);

        v20 = slot->v20;
        __asm__("" : "+r"(v20));
        VU0_LQC2(31, 0, v1);
        VU0_LQC2(30, 0, v0);
        VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, v20);

        slot->f10 = slot->v20[1];
        slot->v20[1] = slot->v20[3] = 0.0f;
        slot->f08 = rcVec3fLength(v20);
        rcVec3fNormalize(v20);
        slot->f0C = func_001A32A0(v20);
    }

    {
        RcefWork3F30 *w = &D_00313F30_work;
        register float one __asm__("$f1") = 1.0f;
        float cnt = (float)w->count;
        register float *p310 __asm__("$2") = w->v310;
        register int ki __asm__("$3");
        float inv;
        __asm__("" : "+r"(p310) : "f"(one));
        inv = one / cnt;
        MIPS_MFC1(ki, inv);
        VU0_LQC2(31, 0, p310);
        VU0_QMTC2_NI(30, ki);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, p310);
    }
}
extern double D_0056DE08;
float func_0018F0E8(float *a, float *b);
void func_001A32F8(float *out, float a);

void func_001A2880(float angle)
{
    float direction[4];
    int i = 0;
    RcefSlot30 *slot;
    func_001A32F8(direction, angle);
    slot = D_00313F30_work.slots;
    for (; i < D_00313F30_work.count; i++, slot++) {
        if (!(slot->flags & 1)) {
            double delta = func_002E93A0(func_0018F0E8(direction, slot->v20));
            if (delta < 0.0) {
                delta = 0.0 - delta;
            }
            if (delta < 0.0872664600610733) {
                slot->flags |= 1;
                slot->timer = D_00313F30_work.init_timer;
            }
        }
        if ((slot->flags & 1) && !(slot->flags & 2)) {
            if (slot->timer == 0 || --slot->timer == 0) {
                slot->flags |= 2;
            }
        }
    }
}

s32 func_001A29A0(s32 arg0) {
    s32 _bit_v;
    u8 *_base_p = (u8 *)&D_00313F30;
    _bit_v = (*(u16 *)((arg0 * 0x30) + _base_p)) & 2;
    return _bit_v != 0;
}

void func_001A29C8(int i)
{
    D_00313F30[i].flags = 0;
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
    RcefSlot30 *base = D_00313F30;
    return base[arg0].f08;
}

float func_001A2A28(void)
{
    return D_00314234;
}

float func_001A2A38(s32 arg0) {
    RcefSlot30 *base = D_00313F30;
    return base[arg0].f0C;
}

float func_001A2A58(s32 arg0) {
    RcefSlot30 *base = D_00313F30;
    return base[arg0].f10;
}

void func_001A2A78(float *dst)
{
    VU0_LQC2(31, 0, D_00314240);
    VU0_SQC2(31, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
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
    while ((c = (Chr *)func_00102A60()) != 0) {
        if (func_00102A48(c) == a0) {
            ret = c;
            break;
        }
    }
    return ret;
}

int _m2c_func_001A2B58_MsEffectReady(int id, int flag) __asm__("MsEffectReady");
void func_001A2B58(s32 arg0) {
    _m2c_func_001A2B58_MsEffectReady(D_00313CB4, arg0 != 0);
}

extern s32 _m2c_func_001A2B68_D_00313E48 __asm__("D_00313E48");
void func_001A2B68(void) {
    MsEffectEndMotion(_m2c_func_001A2B68_D_00313E48, 0);
}

s32 _m2c_func_001A2B78_MsSetMove() __asm__("MsSetMove");
void func_001A2B78(void) {
    _m2c_func_001A2B78_MsSetMove();
}

void func_001A2B80(int id, int b) {
    func_001CE050(id, b);
}

void func_001A2B88(s32 arg0) {
    MsEffectEndMotion(arg0, 0);
}

typedef struct RcefShuffleCtx {
    u8 pad0[0x19C];
    s32 count;
    s32 arr[25];
} RcefShuffleCtx;

extern RcefShuffleCtx D_00313CB0_shuf __asm__("D_00313CB0");

void func_001A2B90(void) {
    RcefShuffleCtx *ctx = &D_00313CB0_shuf;
    s32 count = ctx->count;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 j = func_002EFD78() % (count - i);
        s32 tmp = ctx->arr[i];
        ctx->arr[i] = ctx->arr[j];
        ctx->arr[j] = tmp;
    }
}

void func_001A2C20(void)
{
    RcefShuffleCtx *ctx = &D_00313CB0_shuf;
    int n = ctx->count;
    int last = n - 1;
    int half = n / 2;
    int i;
    int j;
    int t1, t2;

    for (i = 0; i < half; i++) {
        j = last - i;
        t1 = ctx->arr[i];
        t2 = ctx->arr[j];
        ctx->arr[i] = t2;
        ctx->arr[j] = t1;
    }
}

void _m2c_func_001A2C80_MsSetChrPos(int id, float *pos) __asm__("MsSetChrPos");
void func_001A2C80(s32 arg0, float *arg1) {
    _m2c_func_001A2C80_MsSetChrPos(arg0, arg1);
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
    VU0_LQC2(31, 0, row); \
    VU0_QMTC2_NI(30, s); \
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x"); \
    VU0_SQC2(31, 0, row)

void func_001A2CC8(float *matrix)
{
    u32 scale = 0x42C80000; /* 100.0f */

    RCEF_SCALE_ROW(matrix, scale);
    RCEF_SCALE_ROW(matrix + 4, scale);
    RCEF_SCALE_ROW(matrix + 8, scale);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_001A2D10(float *matrix)
{
    register u32 scale __asm__("$3") = 0x3C23D70A; /* 0.01f; DEBT(REG): the original keeps the two-instruction constant in v1 */

    RCEF_SCALE_ROW(matrix, scale);
    RCEF_SCALE_ROW(matrix + 4, scale);
    RCEF_SCALE_ROW(matrix + 8, scale);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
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

    MIPS_MFC1(ki, k);
    VU0_LQC2(31, 0, v);
    VU0_QMTC2_NI(30, ki);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, v);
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
    VU0_LQC2(31, 0, m + 12);
    VU0_SQC2(31, 0, c);
}

void func_001A2F50(int a, int b, float *c, float *d)
{
    float m[16];
    float k;
    int ki;
    register float one __asm__("$f1");

    func_001072F8(rcefGetChrHandle(a), b, m);
    k = 1000.0f;
    MIPS_MFC1(ki, k);
    VU0_LQC2(31, 0, c);
    VU0_QMTC2_NI(30, ki);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, c);
    one = 1.0f;
    c[3] = one;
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

int MsSetChrDirF(int id, float v); /* DEBT(TYPE): defined with u8 id, callers do not mask */
void func_001A31A0(s32 arg0, float fparg0) {
    MsSetChrDirF(arg0, func_001A3200(fparg0));
}

float func_001A31D0(int id) {
    float v = 0.0f;

    func_001B6E48(id, &v);
    v = func_001A3200(v);
    return v;
}

extern double D_0056DE10;
extern double D_0056DE18;
double func_002E8D40(double, double);

float func_001A3200(float angle) {
    if (angle < 0.0f) {
        angle = (float)((double)6.2831855f - func_002E8D40((double)(-angle), (double)6.2831855f));
    } else if (angle > 6.2831855f) {
        angle = (float)func_002E8D40((double)angle, (double)6.2831855f);
    }
    return angle;
}

float func_001A32A0(float *v) {
    float r = func_002E93A0(-v[2]);

    if (v[0] > 0.0f) {
        r = 6.2831855f - r;
    }
    return r;
}

void func_001A32F8(float *out, float a) {
    out[0] = -func_002E89C0(a);
    out[1] = 0.0f;
    out[2] = -func_002E8648(a);
    out[3] = 0.0f;
}

float func_001A3348(float a)
{
    return 4.712389f - a;
}

extern int func_002EC198(double, double);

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
    s32 temp_2;

    temp_2 = MsGetWeaponHandle(arg0, 0);
    if (temp_2 != 0) {
        func_00110718(temp_2, arg1 == 0);
    }
}

void func_001A3438(s32 arg0, s32 arg1) {
    s32 temp_2;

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

typedef struct RcefCtx238 {
    u8 pad0[0x204];
    s32 w204;
    float f208;
    s32 w20C;
    s32 w210;
    s32 w214;
    s32 w218;
    s32 w21C;
    s32 w220;
    s32 w224;
    s32 w228;
    s32 w22C;
    s32 w230;
    s32 w234;
} RcefCtx238;

extern RcefCtx238 D_00313CB0;
extern void func_001A01B0(void *ctx, float *c, int frames);
extern void func_001A01E0(void *ctx, float *c0, float *c1, int frames);

void func_001A3568(Vec4 *v)
{
    do {
        v->x = (float)func_002EFD78() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->z = (float)func_002EFD78() * 4.656612873077393e-10f * 2.0f - 1.0f;
        v->y = v->w = 0.0f;
        rcVec3fNormalize(v);
    } while (v->x == 0.0f && v->z == 0.0f);
}

float func_001A3620(float start, float end, float t, int mode)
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
    float c[4];

    c[0] = r;
    c[1] = g;
    c[2] = b;
    c[3] = a;
    func_001A01B0(&D_00313CB0, c, frames);
}

void func_001A3740(u8 r0, u8 g0, u8 b0, u8 a0, u8 r1, u8 g1, u8 b1, u8 a1, int frames)
{
    float c0[4];
    float c1[4];

    c0[0] = r0;
    c0[1] = g0;
    c0[2] = b0;
    c0[3] = a0;
    c1[0] = r1;
    c1[1] = g1;
    c1[2] = b1;
    c1[3] = a1;
    func_001A01E0(&D_00313CB0, c0, c1, frames);
}

s32 _m2c_func_001A37F0_func_001A0210(s32 *) __asm__("func_001A0210");
extern s32 _m2c_func_001A37F0_D_00313CB0 __asm__("D_00313CB0");
void func_001A37F0(void) {
    _m2c_func_001A37F0_func_001A0210(&_m2c_func_001A37F0_D_00313CB0);
}

void func_001A3800(s32 arg0, s32 arg1) {
    func_001C5E90(D_00313CB4, arg0, arg1);
}

void func_001A3818(int a0, int a1, int a2, int a3, float f12)
{
    D_00313CB0.w220 = 1;
    D_00313CB0.w204 = a0;
    D_00313CB0.f208 = f12;
    D_00313CB0.w20C = a1;
    D_00313CB0.w214 = a2;
    D_00313CB0.w218 = a3;
    D_00313CB0.w210 = 0;
}

void func_001A3848(int a0, int a1, int a2)
{
    D_00313CB0.w234 = 1;
    D_00313CB0.w224 = a0;
    D_00313CB0.w228 = a1;
    D_00313CB0.w22C = a2;
    D_00313CB0.w230 = 0;
}

s32 _m2c_func_001A3870_Ch_ClutCreate(Chr *) __asm__("Ch_ClutCreate");
void func_001A3870(s32 arg0) {
    _m2c_func_001A3870_Ch_ClutCreate(rcefGetChrHandle(arg0));
}

u8 *Ch_ClutGetPtr(Chr *chr, int i);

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

void func_001A3A10(s32 arg0, s32 arg1) {
    Ch_SetOrgMatrix(rcefGetChrHandle(arg0), arg1);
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
        register int k0 __asm__("$2");
        register int k1 __asm__("$3");
        register float *p1 __asm__("$2");
        register float *p2 __asm__("$3");
        float f;
        func_002DD0C0(dst, src);
        f = s[0];
        MIPS_MFC1(k0, f);
        VU0_LQC2(31, 0, dst);
        VU0_QMTC2_NI(30, k0);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, dst);
        f = s[1];
        __asm__("" : "+f"(f));
        p1 = dst + 4;
        __asm__("" : "+r"(p1) : "f"(f));
        MIPS_MFC1(k1, f);
        VU0_LQC2(31, 0, p1);
        VU0_QMTC2_NI(30, k1);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, p1);
        f = s[2];
        __asm__("" : "+f"(f));
        p2 = dst + 8;
        __asm__("" : "+r"(p2) : "f"(f));
        MIPS_MFC1(k0, f);
        VU0_LQC2(31, 0, p2);
        VU0_QMTC2_NI(30, k0);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, p2);
        Ch_SetOrgMatrix(c, (s32)dst);
    } else {
        register int k0 __asm__("$2");
        register int k1 __asm__("$3");
        register float *p1 __asm__("$2");
        register float *p2 __asm__("$3");
        float f;
        register float *d __asm__("$16") = D_0065FD80;
        func_002DD0C0(d, src);
        f = s[0];
        MIPS_MFC1(k1, f);
        VU0_LQC2(31, 0, d);
        VU0_QMTC2_NI(30, k1);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, d);
        f = s[1];
        __asm__("" : "+f"(f));
        p1 = d + 4;
        __asm__("" : "+r"(p1) : "f"(f));
        MIPS_MFC1(k1, f);
        VU0_LQC2(31, 0, p1);
        VU0_QMTC2_NI(30, k1);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, p1);
        f = s[2];
        __asm__("" : "+f"(f));
        p2 = d + 8;
        __asm__("" : "+r"(p2) : "f"(f));
        MIPS_MFC1(k0, f);
        VU0_LQC2(31, 0, p2);
        VU0_QMTC2_NI(30, k0);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, p2);
        Ch_SetOrgMatrix(c, (s32)d);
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

    VU0_LQC2(31, 0, in);
    VU0_SQC2(31, 0, a);
    func_001A2DD8(a);
    func_001B6790(id, b);
    func_001A2D58(m);
    op_rt_m_yxz(dst, m, a, b);
}

extern void func_001A2D98(float *m);

void func_001A3C50(int id, int elem, float *dst, float *in)
{
    register int elem_r __asm__("$22") = elem;
    float v0[4];
    float v1[4];
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    Chr *c;
    float k;
    int ki;
    register float *q __asm__("$3");
    register float *p __asm__("$2");

    c = rcefGetChrHandle(id);
    func_002DD128(m3);
    VU0_LQC2(31, 0, in);
    VU0_SQC2(31, 0, v0);
    func_001A2DD8(v0);
    v1[0] = v1[1] = v1[2] = v1[3] = 0.0f;
    op_rt_m_yxz(m0, m3, v0, v1);
    func_002DD128(m1);
    Ch_ElemGetBaseMatrix(c, elem_r, m3);
    k = -0.001f;
    __asm__("" : "+f"(k));
    q = m1 + 12;
    p = m3 + 12;
    __asm__("" : "+r"(q), "+r"(p) : "f"(k));
    MIPS_MFC1(ki, k);
    VU0_LQC2(31, 0, p);
    VU0_QMTC2_NI(30, ki);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, q);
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
    register Chr *c __asm__("$20");
    float k;
    int ki;
    register float *q __asm__("$3");
    register float *p __asm__("$2");

    c = rcefGetChrHandle(id);
    func_002DD128(m3);
    VU0_LQC2(31, 0, in);
    VU0_SQC2(31, 0, v0);
    func_001A2DD8(v0);
    v1[0] = v1[1] = v1[2] = v1[3] = 0.0f;
    op_rt_m_yxz(m0, m3, v0, v1);
    func_002DD128(m1);
    Ch_ElemGetBaseMatrix(c, elem, m3);
    k = -0.001f;
    __asm__("" : "+f"(k));
    q = m1 + 12;
    p = m3 + 12;
    __asm__("" : "+r"(q), "+r"(p) : "f"(k));
    MIPS_MFC1(ki, k);
    VU0_LQC2(31, 0, p);
    VU0_QMTC2_NI(30, ki);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, q);
    func_001A2D98(dst);
    func_002DCE38(dst, m1, dst);
    func_002DCE38(dst, m0, dst);
}

void func_001A3ED8(int id, int elem, float *dst, float *in, float ang)
{
    register int id_r __asm__("$23") = id;
    register float *in_r __asm__("$16") = in;
    register float *m0_r __asm__("$22");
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
    register int ki __asm__("$3");
    register float *q __asm__("$16");
    register float *p __asm__("$2");

    c = rcefGetChrHandle(id);
    func_002DD128(m4);
    VU0_LQC2(31, 0, in_r);
    VU0_SQC2(31, 0, v0);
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
    __asm__("" : "+f"(k));
    q = m2 + 12;
    p = m4 + 12;
    __asm__("" : "+r"(q), "+r"(p) : "f"(k));
    MIPS_MFC1(ki, k);
    VU0_LQC2(31, 0, p);
    VU0_QMTC2_NI(30, ki);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, q);
    func_002DCE08(v1, m1, q);
    VU0_LQC2(31, 0, v1);
    VU0_LQC2(30, 0, q);
    VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
    VU0_SQC2(31, 0, v1);
    func_002DD128(m3);
    q = m3 + 12;
    func_001B6790(id_r, q);
    VU0_LQC2(31, 0, q);
    VU0_LQC2(30, 0, v1);
    VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
    VU0_SQC2(31, 0, q);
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
    register Chr *c __asm__("$18"); /* DEBT(FAKE): keeps the original callee-saved register order */
    int i;
    register float *p __asm__("$3"); /* DEBT(FAKE): original pointer registers */
    register float *q __asm__("$2");
    float k;
    int ki;

    c = rcefGetChrHandle(a);
    i = func_001A3080(a, 0);
    func_001072F8(c, b, m0);
    func_001072F8(c, i, m1);
    p = m0 + 12;
    q = m1 + 12;
    VU0_LQC2(31, 0, p);
    VU0_LQC2(30, 0, q);
    VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
    VU0_SQC2(31, 0, out);
    k = 10.0f;
    MIPS_MFC1(ki, k);
    VU0_LQC2(31, 0, out);
    VU0_QMTC2_NI(30, ki);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, out);
}

s32 _m2c_func_001A4190_func_001A40E0(s32, s32, s32) __asm__("func_001A40E0");
void func_001A4190(s32 arg0, s32 arg1, s32 arg2) {
    _m2c_func_001A4190_func_001A40E0(arg0, func_001A3080(arg0, arg1), arg2);
}

void func_001A41D0(int a, Vec4 *out)
{
    float m[16];

    func_001A2E80(a, 0, m);
    VU0_LQC2(31, 0, m + 8);
    VU0_SQC2(31, 0, out);
    rcVec3fNormalize(out);
}

void func_001A4210(float *m, float *rot)
{
    float v0[4];
    float v1[4];
    register float k __asm__("$f1");
    int ki;
    register float *p __asm__("$6");

    func_002DD128(m);
    v0[0] = v0[1] = v0[2] = v0[3] = 0.0f;
    p = v1;
    k = 651.89862060546875f;
    __asm__("" : "+r"(p), "+f"(k));
    MIPS_MFC1(ki, k);
    VU0_LQC2(31, 0, rot);
    VU0_QMTC2_NI(30, ki);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, p);
    op_rt_m_yxz(m, m, p, v0);
}

int *_m2c_func_001A4288_op_oef2_a_get(int a, int b, int c) __asm__("op_oef2_a_get");
s32 _m2c_func_001A4288_op_oef2_se_on(PtrHolder8 *, s32, s32) __asm__("op_oef2_se_on");
extern s32 _m2c_func_001A4288_D_00313CB8 __asm__("D_00313CB8");
void func_001A4288(s32 arg0) {
    PtrHolder8 *temp_2;

    temp_2 = _m2c_func_001A4288_op_oef2_a_get(_m2c_func_001A4288_D_00313CB8, 6, arg0);
    func_002943B8(temp_2);
    _m2c_func_001A4288_op_oef2_se_on(temp_2, 0x40, 0x100);
}

int *_m2c_func_001A42D0_op_oef2_a_get(int a, int b, int c) __asm__("op_oef2_a_get");
s32 _m2c_func_001A42D0_op_oef2_stream_cue(s32 *, s32, s32) __asm__("op_oef2_stream_cue");
extern s32 _m2c_func_001A42D0_D_00313CB8 __asm__("D_00313CB8");
void func_001A42D0(s32 arg0, s32 arg1) {
    _m2c_func_001A42D0_op_oef2_stream_cue(_m2c_func_001A42D0_op_oef2_a_get(_m2c_func_001A42D0_D_00313CB8, 6, arg0), arg1, 0x800);
}

int *_m2c_func_001A4310_op_oef2_a_get(int a, int b, int c) __asm__("op_oef2_a_get");
s32 _m2c_func_001A4310_op_oef2_se_on(s32 *, s32, s32) __asm__("op_oef2_se_on");
extern s32 _m2c_func_001A4310_D_00313CB8 __asm__("D_00313CB8");
void func_001A4310(s32 arg0) {
    if (op_oef2_sound_cue_check(0x800) == 0) {
        _m2c_func_001A4310_op_oef2_se_on(_m2c_func_001A4310_op_oef2_a_get(_m2c_func_001A4310_D_00313CB8, 6, arg0), 0x40, 0x100);
    }
}

void _m2c_func_001A4370_func_0014D3F0(int a, int b, int c) __asm__("func_0014D3F0");
int *_m2c_func_001A4370_op_oef2_a_get(int a, int b, int c) __asm__("op_oef2_a_get");
extern s32 _m2c_func_001A4370_D_00313CB8 __asm__("D_00313CB8");
void func_001A4370(s32 arg0, s32 arg1) {
    _m2c_func_001A4370_func_0014D3F0(7, arg1, _m2c_func_001A4370_op_oef2_a_get(_m2c_func_001A4370_D_00313CB8, 5, arg0));
}

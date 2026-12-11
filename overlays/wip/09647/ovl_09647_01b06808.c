/* 9647 copy of the 9194 06F20 effect setup; the character handle is fetched after the
 * centre is computed. Overlay-local data keeps the 9194 names (D_01B00xxx at their 9194
 * addresses); the units.json syms must map them to the 9647 layout. */
#include "common.h"
#include "vector_ops.h"

typedef struct VecObj {
    u8 pad00[0x20];
    float v20[4];
} VecObj;

typedef struct FlagObj {
    u8 pad00[0x1B];
    u8 b1B;
} FlagObj;

typedef struct NodeObj {
    u8 pad00[0x14C];
    u8 b14C;
} NodeObj;

typedef struct LinkObj {
    u8 pad00[0x150];
    s32 handle;
    s32 kind;
} LinkObj;

typedef struct OffsetObj {
    u8 pad00[0x30];
    float v30[3];
} OffsetObj;

typedef struct CenterFrame {
    float pos[4];
    float sum[4];
    float origin[4];
} CenterFrame;

typedef struct NodeFlagMsg {
    void *node;
    u8 b4;
    u8 b5;
} NodeFlagMsg;

extern void *D_01B0004C;
extern u8 D_01B00050[];
extern s32 D_01B00668;
extern s32 D_01B00680;
extern s32 D_01B00684;
extern float D_01B00688;
extern u8 D_01B00690[];
extern u8 D_01B007A0[];
extern u8 D_01B007D0[];
extern u8 D_01B00800[];
extern u8 D_01B00830[];
extern void *D_01B00A40;
extern u8 D_01B00A48[];
extern u8 D_01B00A60[];
extern u8 D_01B00A74;
extern FlagObj D_01B00A78;
extern FlagObj D_01B00A98;
extern u8 D_01B00AB8[];
extern u8 D_01B00AD8[];
extern VecObj D_01B00B00;
extern VecObj D_01B00B30;
extern NodeObj D_01B00B60;
extern VecObj D_01B00CB0;
extern VecObj D_01B00F80;
extern float D_01B00FB0[4];
extern float D_01B00FC0[4];
extern float D_01B00FD0[4];
extern float D_01B00FE0[4];
extern s32 D_01B00FF0;
extern OffsetObj D_01B01000;
extern LinkObj D_01B01050;
extern VecObj D_01B011B0;
extern s32 D_01B011E0;
extern s32 D_01B011E4;
extern VecObj D_01B011F0;
extern u8 D_01B015C0[];
extern u8 D_01B17B58[];
extern void *D_01B17B84;
extern u8 D_01C0B2A0[];
extern u8 D_01C8B2A0[];

void func_00110220(s32, float *, float *, float *);
void func_00110648(s32, s32);
float func_001107C0(s32);
float func_001107C8(s32);
float func_001107D0(s32);
float func_00110AF0(s32);
s32 func_001B4E18(s32);
s32 func_001B4E58(s32);
void func_001B6790(s32, float *);
void func_001B6E48(s32, float *);
s32 func_001B6FB8(s32);
void func_001B72F0(s32, float *);
s32 func_001CE920(s32);
void func_002678E0(void *, void *);
void func_00267A68(void *, void *, void *, s32);
void func_00294468(void *, s32, s32);
void func_002944B0(s32, s32, s32, s32);
void func_002B4980(s32);
void *func_002B49A0(s32, s32, s32);
void func_002D02E8(s32, s32, s32, s32);
void func_002DCEC8(float *, float *);
void func_002DD020(float *, float *, float *);
void func_002DD038(float *, float *, float *);
void func_002DD0B0(float *, float *);

void func_01B04D30(void);
void func_01B062B8(void);
void func_01B066E0(void *);
void func_01B0B3B0(void *);
void func_01B0FC38(void *);
void func_01B10108(void *);
void func_01B107A0(void *);
void func_01B11318(void *);
void func_01B113A0(void *);
void func_01B138E8(void *);
void func_01B16308(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL2R(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[1] = b; m[0] = a; name(m); }
#define DEF_CALL3(name) static __inline__ void call_##name(void *a, void *b, void *c) { void *m[3]; m[0] = a; m[1] = b; m[2] = c; name(m); }
#define DEF_CALL5(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e) { void *m[5]; m[2] = c; m[3] = d; m[4] = e; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[2] = c; m[3] = d; m[4] = e; m[5] = f; m[0] = a; m[1] = b; name(m); }

DEF_CALL1(func_01B16308)
DEF_CALL2(func_01B0B3B0)
static __inline__ void call_func_01B0B3B0_r(void *a, void *b) { void *m[2]; m[1] = b; m[0] = a; func_01B0B3B0(m); }
DEF_CALL2(func_01B0FC38)
#define call_r_func_01B0FC38 call_func_01B0FC38_r
static __inline__ void call_func_01B0FC38_r(void *a, void *b) { void *m[2]; m[1] = b; m[0] = a; func_01B0FC38(m); }
static __inline__ void call_func_01B107A0_r(void *a, void *b) { void *m[2]; m[1] = b; m[0] = a; func_01B107A0(m); }
DEF_CALL2(func_01B107A0)
static __inline__ void call_func_01B10108(void *a, void *b, void *c) { void *m[3]; m[1] = b; m[2] = c; m[0] = a; func_01B10108(m); }
DEF_CALL5(func_01B138E8)
static __inline__ void call_func_01B11318(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[2] = c; m[3] = d; m[4] = e; m[5] = f; m[0] = a; m[1] = b; func_01B11318(m); }

static __inline__ void call_func_01B113A0(void *node, u8 b)
{
    NodeFlagMsg m;
    m.node = node;
    m.b5 = b;
    func_01B113A0(&m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    func_002DD0B0(origin, D_01B00FB0);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B00684; i++) {
        if (func_001CE920(D_01B00690[i])) {
            func_001B72F0(D_01B00690[i], pos);
            OVL_VEC3_OP("vsub", pos, pos, origin);
            OVL_VEC3_OP("vadd", sum, sum, pos);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_OP("vadd", dst, origin, pos);
    dst[3] = 1.0f;
}

s32 func_01B06808(void)
{
    VecObj *body;
    float dir[4];
    float ofs[4];
    float angle;
    FlagObj *grp;
    /* DEBT(REG): the original keeps the offset vector's address in a saved register
       from the prologue on; a separate pointer reproduces that allocation. */
    float *offset;

    offset = ofs;
    grp = &D_01B00A78;
    func_01B04D30();
    {
        u8 *base = D_01C8B2A0;
        D_01B00A40 = base;
        D_01B0004C = base + 0x48000;
    }

    call_func_01B16308(D_01B00A60);

    call_func_01B16308(D_01B00A48);

    call_func_01B0B3B0(&D_01B00A78, 0);
    D_01B00A78.b1B = 1;

    call_func_01B0B3B0(&D_01B00A98, 0);
    D_01B00A98.b1B = 1;

    call_func_01B0B3B0(D_01B00AB8, 0);

    call_func_01B0B3B0(D_01B00AD8, 0);

    func_001B6790(D_01B00680, D_01B00FB0);
    D_01B00FB0[3] = 1.0f;

    call_func_01B0FC38(&D_01B00F80, grp);

    func_002DD0B0(D_01B00F80.v20, D_01B00FB0);
    D_01B00F80.v20[1] = D_01B00688;

    call_func_01B0FC38_r(&D_01B00CB0, &D_01B00A78);

    calc_center(D_01B00CB0.v20);

    D_01B00FF0 = func_001B4E58(D_01B00680);

    call_func_01B107A0_r(&D_01B00B30, &D_01B00A78);
    *(s32 *)&D_01B00B30.v20[0] = 0;

    func_001B6E48(D_01B00680, &angle);
    *(s32 *)&D_01B00B30.v20[2] = 0;
    *(s32 *)&D_01B00B30.v20[1] = (s32)((4.712389f - angle) * 32768.0f / 3.1415927f);

    call_func_01B0FC38(body = &D_01B00B00, &D_01B00A78);

    func_00110220(D_01B00FF0, &D_01B00B00.v20[0], &D_01B00B00.v20[1], &D_01B00B00.v20[2]);
    D_01B00B00.v20[3] = 1.0f;

    call_func_01B0FC38(&D_01B011F0, &D_01B00A78);
    D_01B011F0.v20[0] = func_001107C0(D_01B00FF0);
    D_01B011F0.v20[1] = func_001107C8(D_01B00FF0);
    D_01B011F0.v20[2] = func_001107D0(D_01B00FF0);
    D_01B011F0.v20[3] = func_00110AF0(D_01B00FF0);

    call_func_01B11318(&D_01B00B60, &D_01B00A78, D_01B00830, body, &D_01B00B30, &D_01B011F0);
    D_01B00B60.b14C = 1;

    call_func_01B113A0(&D_01B00B60, D_01B00A74);

    call_func_01B138E8(&D_01B01050, &D_01B00A78, D_01B007A0, D_01B00800, D_01B007D0);
    D_01B01050.kind = 0x10;
    D_01B01050.handle = D_01B00FF0;

    call_func_01B10108(&D_01B01000, &D_01B00A78, &D_01B01050);
    D_01B01000.v30[0] = -0.3f;
    D_01B01000.v30[1] = -0.2f;
    D_01B01000.v30[2] = 0.0f;

    func_002DD038(D_01B00FC0, D_01B00CB0.v20, D_01B00FB0);

    call_func_01B0FC38_r(&D_01B011B0, &D_01B00A78);

    func_002DCEC8(dir, D_01B00FC0);
    dir[3] = dir[0];
    dir[0] = dir[2];
    dir[2] = -dir[3];
    ofs[1] = D_01B00688;
    ofs[3] = 0.0f;

    switch (D_01B011E4 = func_001B4E18(D_01B00690[0])) {
    case 0x1088:
        D_01B011E0 = 1;
        ofs[0] = dir[0] * 300.0f;
        ofs[2] = dir[2] * 300.0f;
        func_002DD020(D_01B00FD0, D_01B00CB0.v20, offset);
        ofs[0] = dir[0] * 200.0f;
        ofs[2] = dir[2] * 200.0f;
        func_002DD038(ofs, D_01B00CB0.v20, ofs);
        break;
    case 0x1089:
        D_01B011E0 = 1;
        ofs[0] = dir[0] * -200.0f;
        ofs[2] = dir[2] * -200.0f;
        func_002DD020(D_01B00FD0, D_01B00CB0.v20, offset);
        ofs[0] = dir[0] * -300.0f;
        ofs[2] = dir[2] * -300.0f;
        func_002DD038(ofs, D_01B00CB0.v20, offset);
        break;
    case 0x108C:
        D_01B011E0 = 1;
        goto common;
    case 0x1071:
        D_01B011E0 = 1;
        switch (func_001B6FB8(D_01B00690[0])) {
        case 0:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            D_01B00CB0.v20[1] -= 160.0f;
            func_002DD020(D_01B00FD0, D_01B00CB0.v20, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            func_002DD038(ofs, D_01B00CB0.v20, offset);
            break;
        case 2:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            D_01B00CB0.v20[1] -= 120.0f;
            func_002DD020(D_01B00FD0, D_01B00CB0.v20, offset);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            func_002DD038(offset, D_01B00CB0.v20, offset);
            break;
        default:
            goto common;
        }
        break;
    case 0x106B:
        D_01B011E0 = 2;
        goto common;
    default:
        D_01B011E0 = 0;
    common:
        ofs[0] = dir[0] * 90.0f;
        ofs[2] = dir[2] * 90.0f;
        func_002DD020(D_01B00FD0, D_01B00CB0.v20, offset);
        ofs[0] = dir[0] * 120.0f;
        ofs[2] = dir[2] * 120.0f;
        func_002DD038(offset, D_01B00CB0.v20, offset);
        break;
    }

    func_002DD038(D_01B00FE0, offset, D_01B00FD0);
    D_01B00FE0[1] = 0.0f;

    func_002B4980(D_01B00668);
    D_01B17B84 = func_002B49A0(D_01B00668, 8, 0);

    func_002678E0(D_01B17B84, D_01B00050);

    func_00267A68(D_01B17B58, D_01B17B84, D_01C0B2A0, 0x80000);

    func_002D02E8(D_01B00668, 0, 1000, 2);

    func_002944B0(D_01B00668, 0, 1000, 2);

    func_00294468(func_002B49A0(D_01B00668, 6, 4), 0, 2);

    func_01B066E0(D_01B015C0);

    func_01B062B8();

    func_00110648(D_01B00FF0, 0);
    return 0;
}

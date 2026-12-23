#include "common.h"
#include "vector_ops.h"

typedef struct VecObj_09194_01b06f20 {
    u8 pad00[0x20];
    float v20[4];
} VecObj_09194_01b06f20;

typedef struct FlagObj_09194_01b06f20 {
    u8 pad00[0x1B];
    u8 b1B;
} FlagObj_09194_01b06f20;

typedef struct NodeObj_09194_01b06f20 {
    u8 pad00[0x14C];
    u8 b14C;
} NodeObj_09194_01b06f20;

struct Chr;
struct Oef2Hdr;

typedef struct LinkObj_09194_01b06f20 {
    u8 pad00[0x150];
    struct Chr *handle;
    s32 kind;
} LinkObj_09194_01b06f20;

typedef struct OffsetObj_09194_01b06f20 {
    u8 pad00[0x30];
    float v30[3];
} OffsetObj_09194_01b06f20;

typedef struct CenterFrame_09194_01b06f20 {
    float pos[4];
    float sum[4];
    float origin[4];
} CenterFrame_09194_01b06f20;

typedef struct NodeFlagMsg_09194_01b06f20 {
    void *node;
    u8 b4;
    u8 b5;
} NodeFlagMsg_09194_01b06f20;

extern void *D_01B0004C;
extern u8 D_01B00050[];
extern struct Oef2Hdr *D_01B00668;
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
extern FlagObj_09194_01b06f20 D_01B00A78;
extern FlagObj_09194_01b06f20 D_01B00A98;
extern u8 D_01B00AB8[];
extern u8 D_01B00AD8[];
extern VecObj_09194_01b06f20 D_01B00B00;
extern VecObj_09194_01b06f20 D_01B00B30;
extern NodeObj_09194_01b06f20 D_01B00B60;
extern VecObj_09194_01b06f20 D_01B00CB0;
extern VecObj_09194_01b06f20 D_01B00F80;
extern float D_01B00FB0[4];
extern float D_01B00FC0[4];
extern float D_01B00FD0[4];
extern float D_01B00FE0[4];
extern struct Chr *D_01B00FF0;
extern OffsetObj_09194_01b06f20 D_01B01000;
extern LinkObj_09194_01b06f20 D_01B01050;
extern VecObj_09194_01b06f20 D_01B011B0;
extern s32 D_01B011E0;
extern s32 D_01B011E4;
extern VecObj_09194_01b06f20 D_01B011F0;
extern u8 D_01B015C0[];
extern u8 D_01B17B58[];
extern void *D_01B17B84;
extern u8 D_01C0B2A0[];
extern u8 D_01C8B2A0[];

void Ch_GetPos(struct Chr *, float *, float *, float *);
int Ch_EnClip(struct Chr *, s32);
float Ch_GetScaleX(struct Chr *);
float Ch_GetScaleY(struct Chr *);
float Ch_GetScaleZ(struct Chr *);
float Ch_GetDataScale(struct Chr *chr);
int MsGetChrModelID(s32);
struct Chr *MsGetChrHandle(s32);
int MsGetChrPos(s32, float *);
int MsGetChrDir(s32, float *);
int MsGetChrMotionLevel(int);
s32 MsGetChrBtlPos(int, float *);
s8 MsEffectGetTargetFlag(u8);
void _pppInitData(void *, void *);
void pppInitEnv(void *, void *, void *, s32);
int op_oef2_stream_cue(void *, s32, s32);
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
void op_oef2_set2(struct Oef2Hdr *);
void *op_oef2_a_get(struct Oef2Hdr *, int, int);
int op_oef2_tex_clut_cue_multi(struct Oef2Hdr *p, u16 start, u16 end, int mask);
void sceVu0Normalize(float *, float *);
void sceVu0AddVector(float *, float *, float *);
void sceVu0SubVector(float *, float *, float *);
void sceVu0CopyVector(float *, float *);

void ego_targets_init_battle(void);
void energy_ray_camera_start(void);
void energy_ray_scene_start(void *);
void func_01B0BAC0(void *);
void func_01B10348(void *);
void func_01B10818(void *);
void func_01B10EB0(void *);
void func_01B11A28(void *);
void func_01B11AB0(void *);
void func_01B13FF8(void *);
void EgoTaskTag_init(void *);

typedef struct { void *obj; } PtrMsg_09194_01b06f20;
typedef struct { void *obj; s32 arg; } InitMsg_09194_01b06f20;
typedef struct { void *obj; FlagObj_09194_01b06f20 *grp; } AttachMsg_09194_01b06f20;
typedef struct { OffsetObj_09194_01b06f20 *obj; FlagObj_09194_01b06f20 *grp; LinkObj_09194_01b06f20 *link; } OffsetMsg_09194_01b06f20;
typedef struct { LinkObj_09194_01b06f20 *obj; FlagObj_09194_01b06f20 *grp; void *a; void *b; void *c; } LinkMsg_09194_01b06f20;
typedef struct { NodeObj_09194_01b06f20 *obj; FlagObj_09194_01b06f20 *grp; void *res; VecObj_09194_01b06f20 *pos; VecObj_09194_01b06f20 *rot; VecObj_09194_01b06f20 *scale; } NodeMsg_09194_01b06f20;

static __inline__ void call_func_01B16A18(void *a) { PtrMsg_09194_01b06f20 m; m.obj = a; EgoTaskTag_init(&m); }
static __inline__ void call_func_01B0BAC0(void *a, s32 b) { InitMsg_09194_01b06f20 m; m.obj = a; m.arg = b; func_01B0BAC0(&m); }
static __inline__ void call_func_01B10348(void *a, FlagObj_09194_01b06f20 *b) { AttachMsg_09194_01b06f20 m; m.obj = a; m.grp = b; func_01B10348(&m); }
static __inline__ void call_func_01B10EB0(void *a, FlagObj_09194_01b06f20 *b) { AttachMsg_09194_01b06f20 m; m.obj = a; m.grp = b; func_01B10EB0(&m); }
static __inline__ void call_func_01B10818(OffsetObj_09194_01b06f20 *a, FlagObj_09194_01b06f20 *b, LinkObj_09194_01b06f20 *c) { OffsetMsg_09194_01b06f20 m; m.obj = a; m.grp = b; m.link = c; func_01B10818(&m); }
static __inline__ void call_func_01B13FF8(LinkObj_09194_01b06f20 *a, FlagObj_09194_01b06f20 *b, void *c, void *d, void *e) { LinkMsg_09194_01b06f20 m; m.obj = a; m.grp = b; m.a = c; m.b = d; m.c = e; func_01B13FF8(&m); }
static __inline__ void call_func_01B11A28(NodeObj_09194_01b06f20 *a, FlagObj_09194_01b06f20 *b, void *c, VecObj_09194_01b06f20 *d, VecObj_09194_01b06f20 *e, VecObj_09194_01b06f20 *f) { NodeMsg_09194_01b06f20 m; m.obj = a; m.grp = b; m.res = c; m.pos = d; m.rot = e; m.scale = f; func_01B11A28(&m); }

static __inline__ void call_func_01B11AB0(void *node, u8 b)
{
    NodeFlagMsg_09194_01b06f20 m;
    m.node = node;
    m.b5 = b;
    func_01B11AB0(&m);
}

#define SHARED_FN calc_center
#include "shared/calc_center_09194.inc.c"
#undef SHARED_FN

s32 energy_ray_init(void)
{
    float dir[4];
    float ofs[4];
    float angle;

    /* DEBT(FAKE): an empty asm that claims to write dir[0]. It emits nothing, but the call
       below must wait for it, which delays that call one issue slot in the first scheduling
       pass and gives retail's order for the setup that follows it. */
    __asm__("" : "=m"(dir[0]));
    ego_targets_init_battle();
    {
        u8 *base = D_01C8B2A0;
        D_01B00A40 = base;
        D_01B0004C = base + 0x48000;
    }

    call_func_01B16A18(D_01B00A60);

    call_func_01B16A18(D_01B00A48);

    call_func_01B0BAC0(&D_01B00A78, 0);
    D_01B00A78.b1B = 1;

    call_func_01B0BAC0(&D_01B00A98, 0);
    D_01B00A98.b1B = 1;

    call_func_01B0BAC0(D_01B00AB8, 0);

    call_func_01B0BAC0(D_01B00AD8, 0);

    MsGetChrPos(D_01B00680, D_01B00FB0);
    D_01B00FB0[3] = 1.0f;

    call_func_01B10348(&D_01B00F80, &D_01B00A78);

    sceVu0CopyVector(D_01B00F80.v20, D_01B00FB0);
    D_01B00F80.v20[1] = D_01B00688;

    D_01B00FF0 = MsGetChrHandle(D_01B00680);

    call_func_01B10348(&D_01B00CB0, &D_01B00A78);

    calc_center(D_01B00CB0.v20);

    call_func_01B10EB0(&D_01B00B30, &D_01B00A78);
    *(s32 *)&D_01B00B30.v20[0] = 0;

    MsGetChrDir(D_01B00680, &angle);
    *(s32 *)&D_01B00B30.v20[2] = 0;
    *(s32 *)&D_01B00B30.v20[1] = (s32)((4.712389f - angle) * 32768.0f / 3.1415927f);

    call_func_01B10348(&D_01B00B00, &D_01B00A78);

    Ch_GetPos(D_01B00FF0, &D_01B00B00.v20[0], &D_01B00B00.v20[1], &D_01B00B00.v20[2]);
    D_01B00B00.v20[3] = 1.0f;

    call_func_01B10348(&D_01B011F0, &D_01B00A78);
    D_01B011F0.v20[0] = Ch_GetScaleX(D_01B00FF0);
    D_01B011F0.v20[1] = Ch_GetScaleY(D_01B00FF0);
    D_01B011F0.v20[2] = Ch_GetScaleZ(D_01B00FF0);
    D_01B011F0.v20[3] = Ch_GetDataScale(D_01B00FF0);

    call_func_01B11A28(&D_01B00B60, &D_01B00A78, D_01B00830, &D_01B00B00, &D_01B00B30, &D_01B011F0);
    D_01B00B60.b14C = 1;

    call_func_01B11AB0(&D_01B00B60, D_01B00A74);

    call_func_01B13FF8(&D_01B01050, &D_01B00A78, D_01B007A0, D_01B00800, D_01B007D0);
    D_01B01050.kind = 0x10;
    D_01B01050.handle = D_01B00FF0;

    call_func_01B10818(&D_01B01000, &D_01B00A78, &D_01B01050);
    D_01B01000.v30[0] = -0.3f;
    D_01B01000.v30[1] = -0.2f;
    D_01B01000.v30[2] = 0.0f;

    sceVu0SubVector(D_01B00FC0, D_01B00CB0.v20, D_01B00FB0);

    call_func_01B10348(&D_01B011B0, &D_01B00A78);

    sceVu0Normalize(dir, D_01B00FC0);
    dir[3] = dir[0];
    dir[0] = dir[2];
    dir[2] = -dir[3];
    ofs[1] = D_01B00688;
    ofs[3] = 0.0f;

    switch (D_01B011E4 = MsGetChrModelID(D_01B00690[0])) {
    case 0x1088:
        D_01B011E0 = 1;
        ofs[0] = dir[0] * 300.0f;
        ofs[2] = dir[2] * 300.0f;
        sceVu0AddVector(D_01B00FD0, D_01B00CB0.v20, ofs);
        ofs[0] = dir[0] * 200.0f;
        ofs[2] = dir[2] * 200.0f;
        sceVu0SubVector(ofs, D_01B00CB0.v20, ofs);
        break;
    case 0x1089:
        D_01B011E0 = 1;
        ofs[0] = dir[0] * -200.0f;
        ofs[2] = dir[2] * -200.0f;
        sceVu0AddVector(D_01B00FD0, D_01B00CB0.v20, ofs);
        ofs[0] = dir[0] * -300.0f;
        ofs[2] = dir[2] * -300.0f;
        sceVu0SubVector(ofs, D_01B00CB0.v20, ofs);
        break;
    case 0x108C:
        D_01B011E0 = 1;
        goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x1071:
        D_01B011E0 = 1;
        switch (MsGetChrMotionLevel(D_01B00690[0])) {
        case 0:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            D_01B00CB0.v20[1] -= 160.0f;
            sceVu0AddVector(D_01B00FD0, D_01B00CB0.v20, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, D_01B00CB0.v20, ofs);
            break;
        case 2:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            D_01B00CB0.v20[1] -= 120.0f;
            sceVu0AddVector(D_01B00FD0, D_01B00CB0.v20, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, D_01B00CB0.v20, ofs);
            break;
        default:
            goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x106B:
        D_01B011E0 = 2;
        goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
    default:
        D_01B011E0 = 0;
    common:
        ofs[0] = dir[0] * 90.0f;
        ofs[2] = dir[2] * 90.0f;
        sceVu0AddVector(D_01B00FD0, D_01B00CB0.v20, ofs);
        ofs[0] = dir[0] * 120.0f;
        ofs[2] = dir[2] * 120.0f;
        sceVu0SubVector(ofs, D_01B00CB0.v20, ofs);
        break;
    }

    sceVu0SubVector(D_01B00FE0, ofs, D_01B00FD0);
    D_01B00FE0[1] = 0.0f;

    op_oef2_set2(D_01B00668);
    D_01B17B84 = op_oef2_a_get(D_01B00668, 8, 0);

    _pppInitData(D_01B17B84, D_01B00050);

    pppInitEnv(D_01B17B58, D_01B17B84, D_01C0B2A0, 0x80000);

    op_oef2_tex_clut_cue_multi(D_01B00668, 0, 1000, 2);

    op_oef2_sound_cue_multi(D_01B00668, 0, 1000, 2);

    op_oef2_stream_cue(op_oef2_a_get(D_01B00668, 6, 4), 0, 2);

    energy_ray_scene_start(D_01B015C0);

    energy_ray_camera_start();

    Ch_EnClip(D_01B00FF0, 0);
    return 0;
}

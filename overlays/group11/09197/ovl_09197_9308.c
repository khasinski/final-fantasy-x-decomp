#include "p6_overlay.h"
#include "anchor_emitter.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;
    float f1C;
    float f20;
    u8 pad24[0x04];
    int w28;
} Ctx9308;

typedef struct {
    void *p00;
    Ctx9308 *ctx;
} Arg9308;

typedef struct {
    u8 pad00[0x30];
    u8 b30;
    u8 b31;
} ObjEE0;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    u8 pad68[0x10];
    u8 b78;
} ObjFade;

typedef struct {
    u8 pad00[0x44];
    float f44;
    float f48;
    float f4C;
} ObjF20;

typedef struct {
    u8 pad00[0x20];
    union {
        int i[4];
        float f[4];
    } v20_09197_9308;
} Elem30;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
    u8 pad14D[3];
} Obj150;

typedef struct {
    SpriteAnchor anchor;
    u8 padE0[0x70];
    void *w150;
    int w154;
} Obj1180;

typedef struct {
    void *p00;
    void *p04;
} Cmd2_09197_9308;

typedef struct {
    void *p00;
    int w04;
    float f08;
    float f0C;
} Cmd4F;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
} Cmd6_09197_9308;

extern void *D_01B006E0;
extern int D_01B006E8;
extern u8 D_01B006F8;
extern u8 D_01B00810[];
extern u8 D_01B00840[];
extern u8 D_01B00870[];
extern u8 D_01B008A0[];
extern u8 D_01B00AC8[];
extern EgoNode D_01B00AE8;
extern EgoIVec D_01B00B10[];
extern EgoVec D_01B00B70[];
extern Obj150 D_01B00C00;
extern Obj150 D_01B00D50;
extern SpriteOrigin D_01B00EA0;
extern ObjEE0 D_01B00EE0;
extern ObjF20 D_01B00F20;
extern u8 D_01B00F80[];
extern u8 D_01B01080[];
extern Obj1180 D_01B01180;
extern EgoAncBldAnchor D_01B012E0;
extern ObjFade D_01B03350;
extern ObjFade D_01B033B0;
extern ObjFade D_01B03470;
extern struct Chr *D_01B08AF0;
extern u8 D_01B08AF8[];
extern u8 D_01B08B30[];
extern u8 D_01B08B68[];
extern u8 D_01B14860[];
extern void *D_01B1488C;

extern void MsEffectEndMotion(int, int);

extern void EgoLookAng_init(void *);
extern void EgdBlur_init(void *);
extern void func_01B0B290(void *);
extern void EgoNode_detach(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoBgAmb_init(void *);
extern void EgoBgAmb_cleanup(void *);
extern void func_01B0C648(void *);
extern void EgoBgAmb_start_fade(void *);
extern void func_01B0CA78(void *);
extern void func_01B0CAC8(void *);
extern void func_01B0CB70(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B0D730(void *);
extern void func_01B0DC00(void *);
extern void EgoOptpos_init(void *);
extern void func_01B0E838(void *);
extern void func_01B0F4F0(void *);
extern void func_01B10DA8(void *);
extern void func_01B11C20(void *);
extern void func_01B11C58(void *);
extern void func_01B124C8(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void call_dc00(void *a0, void *a1) { Cmd2_09197_9308 m; m.p00 = a0; m.p04 = a1; func_01B0DC00(&m); }
static __inline__ void call_optpos(void *a0, void *a1, void *a2, void *a3) { struct { void *a, *b, *c, *d; } m; m.a = a0; m.b = a1; m.c = a2; m.d = a3; EgoOptpos_init(&m); }
static __inline__ void call_bgamb_init(void *a0, void *a1) { Cmd2_09197_9308 m; m.p00 = a0; m.p04 = a1; EgoBgAmb_init(&m); }
static __inline__ void call_bgamb_fade(void *a0, int w04, float f08) { struct { void *p00; int w04; float f08; } m; m.p00 = a0; m.w04 = w04; m.f08 = f08; EgoBgAmb_start_fade(&m); }
static __inline__ void call_ca78(void *a0, void *a1) { Cmd2_09197_9308 m; m.p00 = a0; m.p04 = a1; func_01B0CA78(&m); }
static __inline__ void call_bgval_fade(void *a0, int w04, float f08) { struct { void *p00; int w04; float f08; } m; m.p00 = a0; m.w04 = w04; m.f08 = f08; EgoBgVal_start_fade(&m); }
static __inline__ void call_bgval_fade_t(void *a0, int w04, float f08, float f0C) { Cmd4F m; m.p00 = a0; m.w04 = w04; m.f08 = f08; m.f0C = f0C; EgoBgVal_start_fade_with_threshold(&m); }
static __inline__ void call_blur_init(void *a0, void *a1, void *a2, void *a3) { struct { void *a, *b, *c, *d; } m; m.a = a0; m.b = a1; m.c = a2; m.d = a3; EgdBlur_init(&m); }
static __inline__ void call_scalar_fade(void *a0, int w04, float f08, float f0C) { Cmd4F m; m.p00 = a0; m.w04 = w04; m.f08 = f08; m.f0C = f0C; ego_color_scalar_fade_start(&m); }
static __inline__ void call_e838(EgoIVec *a0, void *a1) { struct { EgoIVec *p00; void *p04; } m; m.p00 = a0; m.p04 = a1; func_01B0E838(&m); }
static __inline__ void call_lookang(void *a0, void *a1, void *a2, void *a3) { struct { void *a, *b, *c, *d; } m; m.a = a0; m.b = a1; m.c = a2; m.d = a3; EgoLookAng_init(&m); }
static __inline__ void call_d730(EgoVec *a0, void *a1) { struct { EgoVec *p00; void *p04; } m; m.p00 = a0; m.p04 = a1; func_01B0D730(&m); }
static __inline__ void init_mat(Obj150 *obj, EgoNode *ringParent, Obj150 *parent, SpriteOrigin *pos, EgoIVec *rot, EgoVec *scl)
{
    struct { Obj150 *obj; EgoNode *ringParent; Obj150 *parent; SpriteOrigin *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B0F4F0(&m);
}
static __inline__ void init_mat_v(Obj150 *obj, EgoNode *ringParent, Obj150 *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl)
{
    struct { Obj150 *obj; EgoNode *ringParent; Obj150 *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B0F4F0(&m);
}
static __inline__ void call_11c58(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) { Cmd6_09197_9308 m; m.p00 = a0; m.p04 = a1; m.p08 = a2; m.p0C = a3; m.p10 = a4; m.p14 = a5; func_01B11C58(&m); }
static __inline__ void call_11c20(void *a0, void *a1) { Cmd2_09197_9308 m; m.p00 = a0; m.p04 = a1; func_01B11C20(&m); }
static __inline__ void call_124c8(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) { Cmd6_09197_9308 m; m.p00 = a0; m.p04 = a1; m.p08 = a2; m.p0C = a3; m.p10 = a4; m.p14 = a5; func_01B124C8(&m); }
static __inline__ void call_10da8(void *a0, void *a1, void *a2, void *a3, void *a4) { struct { void *a, *b, *c, *d, *e; } m; m.a = a0; m.b = a1; m.c = a2; m.d = a3; m.e = a4; func_01B10DA8(&m); }

static __inline__ void init_anchor(EgoAncBldAnchor *obj, EgoNode *parent, void *storage, int cap, int stride, SpriteOrigin *origin, SpriteAnchor *xf)
{
    EgoAncBldAnchorInit m;
    m.object = obj;
    m.parent = parent;
    m.storage = storage;
    m.capacity = cap;
    m.stride = stride;
    m.origin = origin;
    m.transform = xf;
    EgoAncBld_init_anchor(&m);
}

void pain_scene_task(Arg9308 *arg)
{
    void *p30;
    void *p34;
    void *p38;
    void *p3C;
    void *p40;
    void *p44;
    void *p48;
    Ctx9308 *ctx = arg->ctx;

    ctx->f1C += 1.0f / 30.0f;
    ctx->f20 += 1.0f / 30.0f;
    ctx->w28++;

    switch (ctx->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B006E0, 5, 0));

        call_dc00(&D_01B00EE0, D_01B00AC8);

        D_01B00EE0.b30 = D_01B006F8;
        D_01B00EE0.b31 |= 1;
        D_01B08AF0 = MsGetChrHandle(D_01B006E8);

        call_optpos(&D_01B00EA0, D_01B00AC8, D_01B08AF0, (void *)2);
        call_bgamb_init(&D_01B03350, D_01B00AC8);

        D_01B03350.f20 = 128.0f;
        D_01B03350.f24 = 128.0f;
        D_01B03350.f28 = 128.0f;
        D_01B03350.f2C = 128.0f;
        D_01B03350.f30 = 128.0f;
        D_01B03350.f34 = 90.0f;
        D_01B03350.f38 = 90.0f;
        D_01B03350.f3C = 128.0f;
        call_bgamb_fade(&D_01B03350, 1, 0.01f);

        call_ca78(&D_01B033B0, D_01B00AC8);

        D_01B033B0.f20 = 1.0f;
        D_01B033B0.f24 = 1.0f;
        D_01B033B0.f28 = 1.0f;
        D_01B033B0.f2C = 1.0f;
        D_01B033B0.f30 = 0.75f;
        D_01B033B0.f34 = 0.75f;
        D_01B033B0.f38 = 0.75f;
        D_01B033B0.f3C = 1.0f;
        call_bgval_fade(&D_01B033B0, 1, 0.01f);

        call_blur_init(&D_01B03470, &D_01B00AE8, &D_01B00EA0, D_01B008A0);

        D_01B03470.b78 = 0;
        D_01B03470.f20 = 128.0f;
        D_01B03470.f24 = 128.0f;
        D_01B03470.f28 = 128.0f;
        D_01B03470.f2C = 0.0f;
        D_01B03470.f30 = 128.0f;
        D_01B03470.f34 = 128.0f;
        D_01B03470.f38 = 128.0f;
        D_01B03470.f3C = 90.0f;
        D_01B03470.f60 = 1.0f;
        D_01B03470.f64 = 0.945f;
        call_scalar_fade(&D_01B03470, 0, 0.01f, 0.01f);

        ctx->state = 10;
        /* fallthrough */
    case 10:
        MsEffectSetMotion(D_01B006E8, 0xB8);

        call_e838(&D_01B00B10[0], D_01B00AC8);
        call_lookang(&D_01B00F20, &D_01B00B10[0], &D_01B00EE0, &D_01B00EA0);

        D_01B00F20.f44 = 1.0f;
        D_01B00F20.f48 = 1.0f;
        D_01B00F20.f4C = 1.0f;

        call_d730(&D_01B00B70[0], D_01B00AC8);

        D_01B00B70[0].v.x = 1.0f;
        D_01B00B70[0].v.y = 1.0f;
        D_01B00B70[0].v.z = 1.0f;
        D_01B00B70[0].v.w = 0.14f;
        init_mat(&D_01B00C00, (EgoNode *)D_01B00AC8, (Obj150 *)D_01B008A0, &D_01B00EA0, &D_01B00B10[0], &D_01B00B70[0]);

        D_01B00C00.b14C = 1;
        call_11c58(D_01B08AF8, D_01B00AC8, &D_01B00C00, D_01B00810, D_01B006E0, 0);
        call_11c20(D_01B08AF8, 0);

        ctx->f20 = 0.0f;
        ctx->state = 20;
        /* fallthrough */
    case 20:
        if (ctx->f20 < 2.2f) {
            break;
        }
        call_124c8(D_01B00F80, &D_01B00AE8, &D_01B00C00, D_01B1488C, D_01B14860, 0);

        ctx->state = 30;
        /* fallthrough */
    case 30:
        if (ctx->f20 < 5.0f) {
            break;
        }
        call_10da8(&D_01B01180, D_01B00AC8, D_01B00810, D_01B00870, D_01B00840);

        D_01B01180.w150 = D_01B08AF0;
        D_01B01180.w154 = 14;

        init_anchor(&D_01B012E0, &D_01B00AE8, 0, 0, 0, &D_01B00EA0, &D_01B01180.anchor);

        D_01B012E0.anims[0] = op_oef2_a_get(D_01B006E0, 9, 0);
        D_01B012E0.anims[1] = op_oef2_a_get(D_01B006E0, 9, 1);
        D_01B012E0.direction[0] = 0.0f;
        D_01B012E0.direction[1] = -1.0f;
        D_01B012E0.direction[2] = -1.0f;
        D_01B012E0.direction[3] = 1.0f;

        D_01B033B0.f30 = 0.005f;
        D_01B033B0.f34 = 0.005f;
        D_01B033B0.f38 = 0.005f;
        D_01B033B0.f3C = 1.0f;
        call_bgval_fade(&D_01B033B0, 1, 0.7f);

        D_01B03470.f3C = 0.0f;
        D_01B03470.f64 = 1.0f;
        call_scalar_fade(&D_01B03470, 1, 0.7f, 0.7f);

        call_11c58(D_01B08B68, D_01B00AC8, &D_01B00C00, D_01B00810, D_01B006E0, (void *)2);
        call_11c20(D_01B08B68, 0);

        ctx->state = 40;
        /* fallthrough */
    case 40:
        if (ctx->f20 < 5.2f) {
            break;
        }
        call_e838(&D_01B00B10[1], D_01B00AC8);

        D_01B00B10[1].v.x = D_01B00B10[0].v.x + 0x8000;
        D_01B00B10[1].v.y = D_01B00B10[0].v.y;
        D_01B00B10[1].v.z = D_01B00B10[0].v.z;

        call_d730(&D_01B00B70[1], D_01B00AC8);

        D_01B00B70[1].v.x = 1.0f;
        D_01B00B70[1].v.y = 1.0f;
        D_01B00B70[1].v.z = 1.0f;
        D_01B00B70[1].v.w = 0.23f;

        call_d730(&D_01B00B70[2], D_01B00AC8);

        Ch_OptposGet(MsGetChrHandle(D_01B006F8), 0x11, &D_01B00B70[2].v);
        D_01B00B70[2].v.w = 1.0f;

        init_mat_v(&D_01B00D50, (EgoNode *)D_01B00AC8, (Obj150 *)D_01B008A0, &D_01B00B70[2], &D_01B00B10[1], &D_01B00B70[1]);

        D_01B00D50.b14C = 1;

        call_124c8(D_01B01080, &D_01B00AE8, &D_01B00D50, D_01B1488C, D_01B14860, (void *)1);

        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B006E0, 5, 0));

        call_11c58(D_01B08B30, D_01B00AC8, &D_01B00D50, D_01B00810, D_01B006E0, (void *)1);
        call_11c20(D_01B08B30, 0);

        MsSetDamage(D_01B006E8, -5, 0);

        {
            ObjFade *f33b0 = &D_01B033B0;
            f33b0->f30 = 1.0f;
            f33b0->f34 = 1.0f;
            f33b0->f38 = 1.0f;
            call_bgval_fade_t(f33b0, 0, 0.02f, 0.999f);
        }

        D_01B03350.f30 = 128.0f;
        D_01B03350.f34 = 128.0f;
        D_01B03350.f38 = 128.0f;
        call_bgamb_fade(&D_01B03350, 0, 0.02f);

        ctx->state++;
        /* fallthrough */
    case 41:
        if (MsEffectCheckMotion(D_01B006E8) == 0) {
            break;
        }
        MsEffectEndMotion(D_01B006E8, 0);
        /* fallthrough */
    case 10000:
        p30 = &D_01B03470;
        EgoNode_detach(&p30);
        p34 = &D_01B03470;
        func_01B0B290(&p34);
        p38 = &D_01B033B0;
        func_01B0CB70(&p38);
        p3C = &D_01B033B0;
        func_01B0CAC8(&p3C);
        p40 = &D_01B03350;
        func_01B0C648(&p40);
        p44 = &D_01B03350;
        EgoBgAmb_cleanup(&p44);
        p48 = arg->p00;
        EgoListItm_unlink(&p48);
        break;
    }
}

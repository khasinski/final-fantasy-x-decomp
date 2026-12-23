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

typedef union {
    Cmd2_09197_9308 c2;
    Cmd4F c4f;
    Cmd6_09197_9308 c6;
    EgoAncBldAnchorInit emitter;
    struct {
        u8 pad00[0x10];
        Cmd6_09197_9308 c6_10;
        u8 pad28[0x08];
    } s;
} StackCmd;

extern void *D_01B006E0;
extern int D_01B006E8;
extern u8 D_01B006F8;
extern u8 D_01B00810[];
extern u8 D_01B00840[];
extern u8 D_01B00870[];
extern u8 D_01B008A0[];
extern u8 D_01B00AC8[];
extern EgoNode D_01B00AE8;
extern Elem30 D_01B00B10[];
extern Elem30 D_01B00B70[];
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

void pain_scene_task(Arg9308 *arg)
{
    StackCmd sc;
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

        sc.c2.p00 = &D_01B00EE0;
        sc.c2.p04 = D_01B00AC8;
        func_01B0DC00(&sc.c2);

        D_01B00EE0.b30 = D_01B006F8;
        D_01B00EE0.b31 |= 1;
        D_01B08AF0 = MsGetChrHandle(D_01B006E8);

        sc.c6.p00 = &D_01B00EA0;
        sc.c6.p04 = D_01B00AC8;
        sc.c6.p08 = D_01B08AF0;
        sc.c6.p0C = (void *)2;
        EgoOptpos_init(&sc.c6);

        sc.c2.p00 = &D_01B03350;
        sc.c2.p04 = D_01B00AC8;
        EgoBgAmb_init(&sc.c2);

        D_01B03350.f20 = 128.0f;
        D_01B03350.f24 = 128.0f;
        D_01B03350.f28 = 128.0f;
        D_01B03350.f2C = 128.0f;
        D_01B03350.f30 = 128.0f;
        D_01B03350.f34 = 90.0f;
        D_01B03350.f38 = 90.0f;
        D_01B03350.f3C = 128.0f;
        sc.c4f.p00 = &D_01B03350;
        sc.c4f.w04 = 1;
        sc.c4f.f08 = 0.01f;
        EgoBgAmb_start_fade(&sc.c4f);

        sc.c2.p00 = &D_01B033B0;
        sc.c2.p04 = D_01B00AC8;
        func_01B0CA78(&sc.c2);

        D_01B033B0.f20 = 1.0f;
        D_01B033B0.f24 = 1.0f;
        D_01B033B0.f28 = 1.0f;
        D_01B033B0.f2C = 1.0f;
        D_01B033B0.f30 = 0.75f;
        D_01B033B0.f34 = 0.75f;
        D_01B033B0.f38 = 0.75f;
        D_01B033B0.f3C = 1.0f;
        sc.c4f.p00 = &D_01B033B0;
        sc.c4f.w04 = 1;
        sc.c4f.f08 = 0.01f;
        EgoBgVal_start_fade(&sc.c4f);

        sc.c6.p00 = &D_01B03470;
        sc.c6.p04 = &D_01B00AE8;
        sc.c6.p08 = &D_01B00EA0;
        sc.c6.p0C = D_01B008A0;
        EgdBlur_init(&sc.c6);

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
        sc.c4f.p00 = &D_01B03470;
        sc.c4f.w04 = 0;
        sc.c4f.f08 = 0.01f;
        sc.c4f.f0C = 0.01f;
        ego_color_scalar_fade_start(&sc.c4f);

        ctx->state = 10;
        /* fallthrough */
    case 10:
        MsEffectSetMotion(D_01B006E8, 0xB8);

        sc.c2.p00 = &D_01B00B10[0];
        sc.c2.p04 = D_01B00AC8;
        func_01B0E838(&sc.c2);

        sc.c6.p00 = &D_01B00F20;
        sc.c6.p04 = &D_01B00B10[0];
        sc.c6.p08 = &D_01B00EE0;
        sc.c6.p0C = &D_01B00EA0;
        EgoLookAng_init(&sc.c6);

        D_01B00F20.f44 = 1.0f;
        D_01B00F20.f48 = 1.0f;
        D_01B00F20.f4C = 1.0f;

        sc.c2.p00 = &D_01B00B70[0];
        sc.c2.p04 = D_01B00AC8;
        func_01B0D730(&sc.c2);

        {
            Cmd6_09197_9308 *c = &sc.s.c6_10;
            /* DEBT(ORDER): Preserve interleaved command and scale stores before linking. */
            ((volatile Cmd6_09197_9308 *)c)->p00 = &D_01B00C00;
            ((volatile float *)&D_01B00B70[0].v20_09197_9308.f[0])[2] = 1.0f;
            ((volatile float *)&D_01B00B70[0].v20_09197_9308.f[0])[3] = 0.14f;
            ((volatile Cmd6_09197_9308 *)c)->p14 = &D_01B00B70[0];
            ((volatile float *)&D_01B00B70[0].v20_09197_9308.f[0])[0] = 1.0f; /* DEBT(FAKE): volatile cast steers store order */
            ((volatile float *)&D_01B00B70[0].v20_09197_9308.f[0])[1] = 1.0f; /* DEBT(FAKE): volatile cast steers store order */
            ((Cmd6_09197_9308 *)c)->p08 = D_01B008A0;
            c->p0C = &D_01B00EA0;
            c->p10 = &D_01B00B10[0];
            c->p04 = D_01B00AC8;
            func_01B0F4F0(c);
        }

        {
            void *p6e0 = D_01B006E0;
            D_01B00C00.b14C = 1;
            sc.c6.p00 = D_01B08AF8;
            sc.c6.p04 = D_01B00AC8;
            sc.c6.p08 = &D_01B00C00;
            sc.c6.p0C = D_01B00810;
            sc.c6.p10 = p6e0;
            sc.c6.p14 = 0;
            func_01B11C58(&sc.c6);
        }

        sc.c2.p00 = D_01B08AF8;
        sc.c2.p04 = 0;
        func_01B11C20(&sc.c2);

        ctx->f20 = 0.0f;
        ctx->state = 20;
        /* fallthrough */
    case 20:
        if (ctx->f20 < 2.2f) {
            break;
        }
        sc.c6.p00 = D_01B00F80;
        sc.c6.p04 = &D_01B00AE8;
        sc.c6.p08 = &D_01B00C00;
        sc.c6.p0C = D_01B1488C;
        sc.c6.p10 = D_01B14860;
        sc.c6.p14 = 0;
        func_01B124C8(&sc.c6);

        ctx->state = 30;
        /* fallthrough */
    case 30:
        if (ctx->f20 < 5.0f) {
            break;
        }
        sc.c6.p00 = &D_01B01180;
        sc.c6.p04 = D_01B00AC8;
        sc.c6.p08 = D_01B00810;
        sc.c6.p0C = D_01B00870;
        sc.c6.p10 = D_01B00840;
        func_01B10DA8(&sc.c6);

        D_01B01180.w150 = D_01B08AF0;
        D_01B01180.w154 = 14;

        sc.emitter.object = &D_01B012E0;
        sc.emitter.parent = &D_01B00AE8;
        sc.emitter.storage = 0;
        sc.emitter.capacity = 0;
        sc.emitter.stride = 0;
        sc.emitter.origin = &D_01B00EA0;
        sc.emitter.transform = &D_01B01180.anchor;
        EgoAncBld_init_anchor(&sc.emitter);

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
        sc.c4f.p00 = &D_01B033B0;
        sc.c4f.w04 = 1;
        sc.c4f.f08 = 0.7f;
        EgoBgVal_start_fade(&sc.c4f);

        D_01B03470.f3C = 0.0f;
        D_01B03470.f64 = 1.0f;
        sc.c4f.p00 = &D_01B03470;
        sc.c4f.w04 = 1;
        sc.c4f.f08 = 0.7f;
        sc.c4f.f0C = 0.7f;
        ego_color_scalar_fade_start(&sc.c4f);

        sc.c6.p00 = D_01B08B68;
        sc.c6.p04 = D_01B00AC8;
        sc.c6.p08 = &D_01B00C00;
        sc.c6.p0C = D_01B00810;
        sc.c6.p10 = D_01B006E0;
        sc.c6.p14 = (void *)2;
        func_01B11C58(&sc.c6);

        sc.c2.p00 = D_01B08B68;
        sc.c2.p04 = 0;
        func_01B11C20(&sc.c2);

        ctx->state = 40;
        /* fallthrough */
    case 40:
        if (ctx->f20 < 5.2f) {
            break;
        }
        sc.c2.p00 = &D_01B00B10[1];
        sc.c2.p04 = D_01B00AC8;
        func_01B0E838(&sc.c2);

        D_01B00B10[1].v20_09197_9308.i[0] = D_01B00B10[0].v20_09197_9308.i[0] + 0x8000;
        D_01B00B10[1].v20_09197_9308.i[1] = D_01B00B10[0].v20_09197_9308.i[1];
        D_01B00B10[1].v20_09197_9308.i[2] = D_01B00B10[0].v20_09197_9308.i[2];

        sc.c2.p00 = &D_01B00B70[1];
        sc.c2.p04 = D_01B00AC8;
        func_01B0D730(&sc.c2);

        D_01B00B70[1].v20_09197_9308.f[0] = 1.0f;
        D_01B00B70[1].v20_09197_9308.f[1] = 1.0f;
        D_01B00B70[1].v20_09197_9308.f[2] = 1.0f;
        D_01B00B70[1].v20_09197_9308.f[3] = 0.23f;

        sc.c2.p00 = &D_01B00B70[2];
        sc.c2.p04 = D_01B00AC8;
        func_01B0D730(&sc.c2);

        Ch_OptposGet(MsGetChrHandle(D_01B006F8), 0x11, D_01B00B70[2].v20_09197_9308.f);
        D_01B00B70[2].v20_09197_9308.f[3] = 1.0f;

        sc.c6.p00 = &D_01B00D50;
        sc.c6.p04 = D_01B00AC8;
        sc.c6.p08 = D_01B008A0;
        sc.c6.p0C = &D_01B00B70[2];
        sc.c6.p10 = &D_01B00B10[1];
        sc.c6.p14 = &D_01B00B70[1];
        func_01B0F4F0(&sc.c6);

        D_01B00D50.b14C = 1;

        sc.c6.p00 = D_01B01080;
        sc.c6.p04 = &D_01B00AE8;
        sc.c6.p08 = &D_01B00D50;
        sc.c6.p0C = D_01B1488C;
        sc.c6.p10 = D_01B14860;
        sc.c6.p14 = (void *)1;
        func_01B124C8(&sc.c6);

        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B006E0, 5, 0));

        sc.c6.p00 = D_01B08B30;
        sc.c6.p04 = D_01B00AC8;
        sc.c6.p08 = &D_01B00D50;
        sc.c6.p0C = D_01B00810;
        sc.c6.p10 = D_01B006E0;
        sc.c6.p14 = (void *)1;
        func_01B11C58(&sc.c6);

        sc.c2.p00 = D_01B08B30;
        sc.c2.p04 = 0;
        func_01B11C20(&sc.c2);

        MsSetDamage(D_01B006E8, -5, 0);

        {
            ObjFade *f33b0 = &D_01B033B0;
            f33b0->f30 = 1.0f;
            f33b0->f34 = 1.0f;
            f33b0->f38 = 1.0f;
            sc.c4f.p00 = f33b0;
            sc.c4f.w04 = 0;
            sc.c4f.f08 = 0.02f;
            sc.c4f.f0C = 0.999f;
            EgoBgVal_start_fade_with_threshold(&sc.c4f);
        }

        D_01B03350.f30 = 128.0f;
        D_01B03350.f34 = 128.0f;
        D_01B03350.f38 = 128.0f;
        sc.c4f.p00 = &D_01B03350;
        sc.c4f.w04 = 0;
        sc.c4f.f08 = 0.02f;
        EgoBgAmb_start_fade(&sc.c4f);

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

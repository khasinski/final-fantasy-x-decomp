#include "effect_character.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;
    EgoChr *p1C;
    u8 pad20[0x08];
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x08];
    int timer;
    u8 pad48[0x04];
    u8 sub4C[0x20];
} Ctx2E70;

typedef struct {
    void *p00;
    Ctx2E70 *ctx;
} Arg2E70;

typedef struct {
    u8 pad00[0x20];
    int v20[4];
    u8 pad30[0x50];
    int w80;
    int w84;
    int w88;
} Obj1000;

typedef struct {
    u8 pad00[0x20];
    float v20[4];
    u8 sub30[0x24];
    float f54;
} Obj1260;

typedef struct {
    void *p00;
    void *p04;
} Cmd2_09245_2e70;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
} Cmd6_09245_2e70;

typedef struct {
    void *p00;
    int w04;
    float f08;
    float f0C;
    float f10;
    float f14;
    int w18;
} Cmd44D0;

extern void *g_effect_oef2;
extern Obj1000 g_launch_rots;
extern Obj1260 g_launch_vecs;
extern u8 g_fall_part_mat[];
extern u8 g_landing_part_mat[];
extern u8 g_landing_part[];
extern u8 g_fall_part[];
extern u8 g_landing_se[];

extern void MsEffectSetSpeed(int, int);
extern void EgoChrDraw_mark_done(void *);
extern void EgoShake_start(void *);
extern void EgoIVec_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoListItm_unlink(void *);

typedef union {
    Cmd2_09245_2e70 c2;
    Cmd6_09245_2e70 c6;
    Cmd44D0 c44d0;
    struct {
        u8 pad00[0x10];
        Cmd6_09245_2e70 c6_10;
        u8 pad28[0x08];
    } s;
} StackCmd_09245;

void heave_launch_task(Arg2E70 *arg)
{
    StackCmd_09245 sc;
    void *p30;
    void *p34;
    Ctx2E70 *ctx = arg->ctx;

retry:
    switch (ctx->state) {
    case 0:
        {
            float t = ctx->f34 - ctx->f30;
            ctx->f34 = t;
            g_launch_rots.w84 += 0x2000;
            g_launch_vecs.f54 -= ctx->f28 * t;
            g_launch_rots.w80 = -(int)((1.0f - t) * 32768.0f);
            if (ctx->f34 < 0.0f) {
                ctx->f28 = 0.0f;
                g_launch_rots.w80 = -0x8000;
                ctx->timer = 0;
                {
                    u32 st0 = ctx->state;
                    ctx->state = st0 + 1;
                }
            }
        }
        break;

    case 1:
        if (ctx->timer >= 10) {
            u8 *a48;
            sc.c2.p00 = &g_launch_vecs;
            a48 = g_scene_root;
            sc.c2.p04 = a48;
            func_01B08CE8(&sc.c2);

            g_launch_vecs.v20[0] = 1.0f;
            g_launch_vecs.v20[1] = 1.0f;
            g_launch_vecs.v20[2] = 1.0f;
            g_launch_vecs.v20[3] = 1.0f;

            sc.c2.p00 = &g_launch_rots;
            sc.c2.p04 = a48;
            EgoIVec_init(&sc.c2);

            {
                Cmd6_09245_2e70 *c = &sc.s.c6_10;
                g_launch_rots.v20[0] = 0;
                g_launch_rots.v20[1] = 0;
                g_launch_rots.v20[2] = 0;
                c->p00 = g_fall_part_mat;
                c->p04 = a48;
                c->p08 = g_root_mat;
                c->p0C = g_launch_vecs.sub30;
                c->p10 = &g_launch_rots;
                c->p14 = &g_launch_vecs;
                func_01B09E70(c);
            }

            sc.c6.p00 = g_fall_part;
            sc.c6.p04 = g_effect_root;
            sc.c6.p08 = g_fall_part_mat;
            sc.c6.p0C = g_particle_cfg;
            sc.c6.p10 = g_particle_heap_mgr;
            sc.c6.p14 = (void *)3;
            EgoNdPart_init(&sc.c6);

            ctx->state++;
        }
        /* fallthrough */
    case 2:
        g_launch_vecs.f54 -= ctx->f28;
        g_launch_rots.w84 += 0x2000;
        ctx->f28 -= 0.4f;
        if (g_launch_vecs.f54 >= ctx->f2C) {
            {
                void *b1b00 = g_landing_part_mat;
                sc.c6.p00 = g_landing_part;
                sc.c6.p04 = g_effect_root;
                sc.c6.p08 = b1b00;
                sc.c6.p0C = g_particle_cfg;
                sc.c6.p10 = g_particle_heap_mgr;
                sc.c6.p14 = 0;
                EgoNdPart_init(&sc.c6);
            }

            MsEffectSetSpeed(ctx->p1C->id, 0);

            sc.c44d0.p00 = g_screen_shake;
            sc.c44d0.w04 = 0;
            sc.c44d0.f08 = 1.0f;
            sc.c44d0.f0C = 0.3f;
            sc.c44d0.f10 = 10.0f;
            sc.c44d0.f14 = 20.0f;
            sc.c44d0.w18 = 1;
            EgoShake_start(&sc.c44d0);

            sc.c6.p00 = g_landing_se;
            sc.c6.p04 = g_scene_root;
            sc.c6.p08 = g_landing_part_mat;
            sc.c6.p0C = g_root_pos;
            sc.c6.p10 = g_effect_oef2;
            sc.c6.p14 = (void *)1;
            EgoSe_init(&sc.c6);

            sc.c2.p00 = g_landing_se;
            sc.c2.p04 = 0;
            EgoSe_start_thunk(&sc.c2);

            sc.c6.p00 = ctx->sub4C;
            sc.c6.p04 = g_scene_root;
            sc.c6.p08 = g_landing_part_mat;
            sc.c6.p0C = g_root_pos;
            sc.c6.p10 = g_effect_oef2;
            sc.c6.p14 = (void *)2;
            EgoSe_init(&sc.c6);

            sc.c2.p00 = ctx->sub4C;
            sc.c2.p04 = 0;
            EgoSe_start_thunk(&sc.c2);

            ctx->timer = 0;
            ctx->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (ctx->timer >= 40) {
            g_launch_rots.w80 = 0;
            g_launch_rots.w84 = 0;
            g_launch_rots.w88 = 0;
            g_launch_vecs.f54 = ctx->f38;
            MsEffectSetSpeed(ctx->p1C->id, 0x100);
            MsEffectSetMotion(ctx->p1C->id, 0x38);
            MsSetDamage(g_caster_id, ctx->p1C->id, 2);
            {
                u32 st = ctx->state;
                ctx->timer = 0;
                ctx->state = st + 1;
            }
        }
        break;

    case 10001:
        if (ctx->timer >= 24) {
            p30 = g_chr_draw;
            EgoChrDraw_mark_done(&p30);
            p34 = arg->p00;
            EgoListItm_unlink(&p34);
        }
        break;
    }

    ctx->timer++;
}

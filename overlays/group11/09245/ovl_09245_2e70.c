#include "scene.h"
#include "ovl_resident.h"
#include "externs.h"

extern void *g_effect_oef2;
extern EgoIVec g_launch_rots[3];
extern EgoVec g_launch_vecs[3];
extern u8 g_fall_part_mat[];
extern u8 g_landing_part_mat[];
extern u8 g_landing_part[];
extern u8 g_fall_part[];
extern u8 g_landing_se[];

extern void MsEffectSetSpeed(int, int);
extern void EgoChrDraw_mark_done(void *);

void heave_launch_task(EgoTaskCall *arg)
{
    union {
        struct {
            void *p00;
            void *p04;
        } c2;
        struct {
            void *p00;
            void *p04;
            void *p08;
            void *p0C;
            void *p10;
            void *p14;
        } c6;
        struct {
            void *p00;
            int w04;
            float f08;
            float f0C;
            float f10;
            float f14;
            int w18;
        } c44d0;
        struct {
            u8 pad00[0x10];
            void *c6_10[6];
            u8 pad28[0x08];
        } s;
    } sc;
    void *p30;
    void *p34;
    HeaveLaunchWork *ctx = arg->context;

retry:
    switch (ctx->state) {
    case 0:
        {
            float t = ctx->f34 - ctx->f30;
            ctx->f34 = t;
            g_launch_rots[2].v.y += 0x2000;
            g_launch_vecs[1].v.y -= ctx->f28 * t;
            g_launch_rots[2].v.x = -(int)((1.0f - t) * 32768.0f);
            if (ctx->f34 < 0.0f) {
                ctx->f28 = 0.0f;
                g_launch_rots[2].v.x = -0x8000;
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
            sc.c2.p00 = &g_launch_vecs[0];
            a48 = g_scene_root;
            sc.c2.p04 = a48;
            func_01B08CE8(&sc.c2);

            g_launch_vecs[0].v.x = 1.0f;
            g_launch_vecs[0].v.y = 1.0f;
            g_launch_vecs[0].v.z = 1.0f;
            g_launch_vecs[0].v.w = 1.0f;

            sc.c2.p00 = &g_launch_rots[0];
            sc.c2.p04 = a48;
            EgoIVec_init(&sc.c2);

            {
                void **c = sc.s.c6_10;
                g_launch_rots[0].v.x = 0;
                g_launch_rots[0].v.y = 0;
                g_launch_rots[0].v.z = 0;
                c[0] = g_fall_part_mat;
                c[1] = a48;
                c[2] = g_root_mat;
                c[3] = &g_launch_vecs[1];
                c[4] = &g_launch_rots[0];
                c[5] = &g_launch_vecs[0];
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
        g_launch_vecs[1].v.y -= ctx->f28;
        g_launch_rots[2].v.y += 0x2000;
        ctx->f28 -= 0.4f;
        if (g_launch_vecs[1].v.y >= ctx->f2C) {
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

            MsEffectSetSpeed(ctx->target->id, 0);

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

            sc.c6.p00 = &ctx->se;
            sc.c6.p04 = g_scene_root;
            sc.c6.p08 = g_landing_part_mat;
            sc.c6.p0C = g_root_pos;
            sc.c6.p10 = g_effect_oef2;
            sc.c6.p14 = (void *)2;
            EgoSe_init(&sc.c6);

            sc.c2.p00 = &ctx->se;
            sc.c2.p04 = 0;
            EgoSe_start_thunk(&sc.c2);

            ctx->timer = 0;
            ctx->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (ctx->timer >= 40) {
            g_launch_rots[2].v.x = 0;
            g_launch_rots[2].v.y = 0;
            g_launch_rots[2].v.z = 0;
            g_launch_vecs[1].v.y = ctx->f38;
            MsEffectSetSpeed(ctx->target->id, 0x100);
            MsEffectSetMotion(ctx->target->id, 0x38);
            MsSetDamage(g_caster_id, ctx->target->id, 2);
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
            p34 = arg->task;
            EgoListItm_unlink(&p34);
        }
        break;
    }

    ctx->timer++;
}

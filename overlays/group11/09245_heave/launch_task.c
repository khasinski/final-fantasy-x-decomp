#include "shared/battle/attack/heave_scene.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"

extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoShake g_screen_shake;
extern u8 g_chr_draw[];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoIVec g_launch_rots[3];
extern EgoVec g_launch_vecs[3];
extern EgoStdMat g_fall_part_mat;
extern EgoStdMat g_landing_part_mat;
extern EgoNdPart g_landing_part;
extern EgoNdPart g_fall_part;
extern EgoSe g_landing_se;

extern void MsEffectSetSpeed(int, int);

static __inline__ void ego_chr_draw_mark_done(void *draw)
{
    void *m = draw;
    EgoChrDraw_mark_done(&m);
}

void heave_launch_task(EgoTaskCall *arg)
{
    HeaveLaunchWork *ctx = arg->context;

retry:
    switch (ctx->state) {
    case 0:
        {
            float t = ctx->turnLeft - ctx->turnStep;
            ctx->turnLeft = t;
            g_launch_rots[2].v.y += 0x2000;
            g_launch_vecs[1].v.y -= ctx->speed * t;
            g_launch_rots[2].v.x = -(int)((1.0f - t) * 32768.0f);
            if (ctx->turnLeft < 0.0f) {
                ctx->speed = 0.0f;
                g_launch_rots[2].v.x = -0x8000;
                ctx->timer = 0;
                ctx->state++;
            }
        }
        break;

    case 1:
        if (ctx->timer >= 10) {
            ego_vec_init(&g_launch_vecs[0], &g_scene_root);
            g_launch_vecs[0].v.x = 1.0f;
            g_launch_vecs[0].v.y = 1.0f;
            g_launch_vecs[0].v.z = 1.0f;
            g_launch_vecs[0].v.w = 1.0f;

            ego_ivec_init(&g_launch_rots[0], &g_scene_root);
            g_launch_rots[0].v.x = 0;
            g_launch_rots[0].v.y = 0;
            g_launch_rots[0].v.z = 0;

            ego_std_mat_init(&g_fall_part_mat, &g_scene_root, &g_root_mat,
                             &g_launch_vecs[1], &g_launch_rots[0], &g_launch_vecs[0]);
            ego_part_init(&g_fall_part, &g_effect_root, &g_fall_part_mat,
                          g_particle_cfg, &g_particle_heap_mgr, 3);

            ctx->state++;
        }
        /* fallthrough */
    case 2:
        g_launch_vecs[1].v.y -= ctx->speed;
        g_launch_rots[2].v.y += 0x2000;
        ctx->speed -= 0.4f;
        if (g_launch_vecs[1].v.y >= ctx->impactY) {
            EgoStdMat *landingMat = &g_landing_part_mat;
            ego_part_init(&g_landing_part, &g_effect_root, landingMat,
                          g_particle_cfg, &g_particle_heap_mgr, 0);

            MsEffectSetSpeed(ctx->target->id, 0);
            ego_shake_start(&g_screen_shake, 0.0f, 1.0f, 0.3f, 10.0f, 20.0f, 1);

            ego_se_init(&g_landing_se, &g_scene_root, landingMat, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(&g_landing_se, 0);

            ego_se_init(&ctx->se, &g_scene_root, landingMat, &g_root_pos, g_effect_oef2, 2);
            ego_se_start(&ctx->se, 0);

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
            g_launch_vecs[1].v.y = ctx->groundY;
            MsEffectSetSpeed(ctx->target->id, 0x100);
            MsEffectSetMotion(ctx->target->id, 0x38);
            MsSetDamage(g_caster_id, ctx->target->id, 2);
            ctx->timer = 0;
            ctx->state++;
        }
        break;

    case 10001:
        if (ctx->timer >= 24) {
            ego_chr_draw_mark_done(g_chr_draw);
            ego_task_unlink(arg->task);
        }
        break;
    }

    ctx->timer++;
}

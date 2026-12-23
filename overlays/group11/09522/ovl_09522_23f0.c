/* 09522: Jecht Bomber, scene task. */
#include "scene.h"
#include "ovl_resident.h"

static __inline__ void light_set_target(ModelLight *light, float level)
{
    light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = level;
    light->color[0] = light->color[1] = light->color[2] = level;
}

void jecht_bomber_scene_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    EffectScene *w = call->context;

again:
    switch (w->state) {
    case 0:
        ego_chr_init(&w->character, &g_ovl_b38, g_ovl_760, 0);
        ego_tgts_init(&w->targets, &g_ovl_b38, g_ovl_760, 0, 0);
        ego_vec_init(&w->origin, &g_ovl_b38);
        ego_chr_get_optpos17_grounded(&w->targets.chrs[0], &w->origin.v, 1);
        w->origin.v.y -= 0.5f;
        w->origin.v.w = 1.0f;
        ego_ivec_init(&w->rotation, &g_ovl_b38);
        ego_chr_get_yaw16(&w->targets.chrs[0], &w->rotation.v);
        ego_vec_init(&w->scale, &g_ovl_b38);
        w->scale.v.x = 1.0f;
        w->scale.v.y = 1.0f;
        w->scale.v.z = 1.0f;
        w->scale.v.w = MsGetChrWidth(w->targets.chrs[0].id) * 0.1f * 0.7f;
        if (w->scale.v.w > 1.0f) {
            w->scale.v.w = 1.0f;
        }
        ego_std_mat_init(&w->target, &g_ovl_b38, &g_ovl_910, &w->origin, &w->rotation, &w->scale);
        ego_part_init(&w->part, &g_ovl_b58, &w->target, g_ovl_d1fc, &g_ovl_d1d0, 0);

        ego_bg_val_init(&g_ovl_b80, &g_ovl_b58);
        light_set_target(&g_ovl_b80, 0.5f);
        ego_bg_val_start_fade(&g_ovl_b80, 0, 0.03f);
        ego_se_init(&w->sound, &g_ovl_b38, &w->target, &g_ovl_880, g_ovl_758, 0);
        ego_se_start(&w->sound, 0);
        jecht_bomber_hit_start(&w->hit, &w->targets.chrs[0]);
        w->state = 20;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 20:
        w->timer = 45;
        w->state = 21;
        /* fallthrough */
    case 21:
        if (w->timer > 0) {
            break;
        }
        light_set_target(&g_ovl_b80, 1.0f);
        ego_bg_val_start_fade_with_threshold(&g_ovl_b80, 0, 0.03f, 1.0f);
        w->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10000:
        ego_tgts_detach(&w->targets);
        ego_tgts_free(&w->targets);
        ego_chr_detach(&w->character);
        ego_chr_restore(&w->character);
        ego_task_unlink(call->task);
        break;
    }
    w->timer--;
    w->frame++;
}

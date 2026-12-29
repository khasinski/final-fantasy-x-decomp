/* Effect 09558 (Passado): the scene task, run every tick by the Ego task queue. The background darkens and a glowing
 * copy of the caster model is drawn over the caster. Then 16 shots follow one another: for each, a mesh flashes at
 * the caster, a hit particle appears at a random place near the first target, and the damage call is made. The task
 * ends when motion, glow, particles and shots are all finished. */
#include "attack_objects.h"
#include "shared/battle/resident_api.h"

static __inline__ void light_set_target(ModelLight *light, float level)
{
    light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = level;
    light->color[0] = light->color[1] = light->color[2] = level;
}

void passado_scene_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    EffectScene *w = call->context;
    s32 finished;

loop:
    switch (w->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, 5, 0));
        ego_chr_init(&w->character, &g_scene_root, g_caster_id, 0);
        ego_tgts_init(&w->targets, &g_scene_root, g_caster_id, 0, 0);
        ego_vec_init(&w->origin, &g_scene_root);
        ego_chr_get_pos(&w->character, &w->origin.v);
        w->origin.v.w = 1.0f;
        ego_vec_init(&w->scale, &g_scene_root);
        ego_chr_get_scale(&w->character, &w->scale.v);
        ego_ivec_init(&w->rotation, &g_scene_root);
        ego_chr_get_yaw16(&w->character, &w->rotation.v);
        ego_std_mat_init(&w->source, &g_scene_root, &g_root_mat, &w->origin, &w->rotation, &w->scale);

        ego_vec_init(&w->targetOrigin, &g_scene_root);
        ego_chr_get_optpos17(&w->targets.chrs[0], &w->targetOrigin.v);
        w->targetOrigin.v.w = 1.0f;
        ego_vec_init(&w->targetScale, &g_scene_root);
        ego_chr_get_scale(&w->targets.chrs[0], &w->targetScale.v);
        ego_std_mat_init(&w->target, &g_scene_root, &g_root_mat, &w->targetOrigin, &w->rotation, &w->targetScale);

        ego_bg_val_init(&g_bg_light, &g_effect_root);
        light_set_target(&g_bg_light, 0.5f);
        ego_bg_val_start_fade(&g_bg_light, 0, 0.03f);
        ego_se_init(&g_start_se, &g_scene_root, &w->source, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_start_se, 0);
        passado_mindy_anim_start(&w->animation, &w->character);
        passado_chr_glow_start(&w->model, &w->character, &w->source, (MdcHdr *)g_glow_mdc_buf, 0x20000);
        w->state = 10;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        if (w->frame < 40) {
            break;
        }
        passado_muzzle_aura_start(&w->attached, &w->source);
        w->state++;
        break;
    case 11:
        if (w->frame < 40) {
            break;
        }
        w->state = 30;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 30:
        passado_emitter_start(&w->emitter, &w->source, &w->target, &w->targets.chrs[0], &w->rotation);
        w->timer = 39;
        w->state++;
        /* fallthrough */
    case 31:
        if (w->timer > 0) {
            break;
        }
        w->animation.state = 10;
        w->timer = 90;
        w->state++;
        break;
    case 32:
        if (w->timer > 0) {
            break;
        }
        w->emitter.state = 10000;
        w->attached.state = 20;
        w->state = 20;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 20:
        w->timer = 20;
        w->state = 21;
        /* fallthrough */
    case 21:
        if (w->timer > 0) {
            break;
        }
        light_set_target(&g_bg_light, 1.0f);
        ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.02f, 1.0f);
        w->state = 10000;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10000:
        /* Every part of the effect sets this value when it has finished. */
        finished = 20000;
        finished &= w->animation.state & 20000;
        finished &= w->attached.state & 20000;
        finished &= w->emitter.state & 20000;
        finished &= w->model.state & 20000;
        if (finished != 0) {
            ego_tgts_detach(&w->targets);
            ego_tgts_free(&w->targets);
            ego_chr_detach(&w->character);
            ego_chr_restore(&w->character);
            ego_task_unlink(call->task);
        }
        break;
    }
    w->frame++;
    w->timer--;
}

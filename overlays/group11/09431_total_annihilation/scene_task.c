/* Effect 09431 (Total Annihilation): main task of the scene. It halves the light of the battle map, starts the
 * caster's motions and then three attacks by frame number: lightning bolts from both sides of the caster (40), homing
 * missiles (102) and two lasers that sweep the ground at the center of the targets (298). Hits are applied by the
 * last bolt, during the missiles and after the lasers' explosions. It ends with the caster's last motion. */
/* The sequence starts the child effects, waits for their frame thresholds, fires the lasers at the
 * mean position of the selected targets and ends when the caster has finished its last motion.
 */
#include "shared/math/vector_ops.h"
#include "scene.h"
#include "shared/battle/resident_api.h"

extern EgoChr g_caster_ego_chr;
extern ModelLight g_bg_light;
extern float g_root_pos_vec[4];
extern u8 g_target_ids[];
extern int g_target_count;

extern void EgoShake_init(void *);
extern void EgoShake_detach(void *);
extern void effect_clear_screen_offset(void *);

static __inline__ void ego_shake_init(EgoShake *shake, EgoNode *parent)
{
    struct { EgoShake *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

static __inline__ void ego_shake_detach(EgoShake *shake)
{
    EgoShake *m = shake;
    EgoShake_detach(&m);
}

static __inline__ void ego_shake_reset(EgoShake *shake)
{
    EgoShake *m = shake;
    effect_clear_screen_offset(&m);
}

static __inline__ void light_set_target(ModelLight *light, float level)
{
    light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = level;
    light->color[0] = light->color[1] = light->color[2] = level;
}

static __inline__ void get_targets_center(float *center)
{
    float pos[4];
    float sum[4];
    float origin[4];
    int i;
    int count = 0;

    sceVu0CopyVector(origin, g_root_pos_vec);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < g_target_count; i++) {
        if (MsEffectGetTargetFlag(g_target_ids[i])) {
            MsGetChrBtlPos(g_target_ids[i], pos);
            OVL_VEC3_SUB(pos, pos, origin);
            OVL_VEC3_ADD(sum, sum, pos);
            count++;
        }
    }
    {
        float scale = 1.0f / count;

        VU0_KE_SCALE_XYZ(pos, sum, scale);
    }
    OVL_VEC3_ADD(center, origin, pos);
    center[3] = 1.0f;
}

void total_annihilation_scene_task(EgoTaskCall *call)
{
    EgoFloat4 center;
    SceneController *w = call->context;

loop:
    switch (w->state) {
    case 0:
        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        ego_tgts_init(&w->targets, &g_scene_root, g_caster_id, 0, 0);
        ego_shake_init(&w->shake, &g_effect_root);
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        light_set_target(&g_bg_light, 0.5f);
        ego_bg_val_start_fade(&g_bg_light, 0, 0.03f);
        ego_bone_pos_init(&w->bonePos, &g_scene_root, g_caster_ego_chr.chr, 112);
        ego_se_init(&w->se, &g_scene_root, &g_root_mat, &w->bonePos.position, g_effect_oef2, 0);
        ego_se_start(&w->se, 0);
        total_annihilation_caster_motion_start(&w->casterMotion, &g_caster_ego_chr);
        w->state = 10;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        if (w->frame >= 40) {
            total_annihilation_bolt_volley_start(&w->boltVolley, &g_caster_ego_chr, &w->targets, &w->bonePos.position);
            w->state++;
        }
        break;
    case 11:
        if (w->frame >= 52) {
            w->state = 30;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        if (w->frame >= 102) {
            total_annihilation_barrage_start(&w->barrage, &g_caster_ego_chr, &w->targets, &w->shake);
            total_annihilation_damage_seq_start(&w->damage, &w->targets);
            w->state = 20;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        if (w->frame >= 298) {
            get_targets_center(&center.x);
            total_annihilation_dual_laser_start(&w->dualLaser, &g_caster_ego_chr, &center, &w->shake, &w->targets);
            w->timer = 40;
            w->state++;
        }
        break;
    case 21:
        if (w->timer <= 0) {
            light_set_target(&g_bg_light, 1.0f);
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.02f, 1.0f);
            w->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (w->casterMotion.state == 20000) {
            ego_shake_detach(&w->shake);
            ego_shake_reset(&w->shake);
            ego_tgts_detach(&w->targets);
            ego_tgts_free(&w->targets);
            ego_chr_detach(&g_caster_ego_chr);
            ego_chr_restore(&g_caster_ego_chr);
            ego_task_unlink(call->task);
        }
        break;
    }
    w->frame++;
    w->timer--;
}

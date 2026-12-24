#include "razzia.h"
#include "p8_particle_setup.h"
#include "model_light_fade.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern int g_caster_id;                  /* battle id of Sandy */
extern ModelLight g_bg_light;           /* light of the background */

struct AtelRumbleBank;
extern void EgoTgts_init(void *m);
extern s32 ego_chr_is_flying(s32 a0);
extern float MsGetChrWidth(s32 a0);
extern void EgoBgVal_init(void *m);
extern void EgoBgVal_start_fade(void *m);
extern void EgoBgVal_start_fade_with_threshold(void *m);

static __inline__ void ego_tgts_init(EgoTgts *group, EgoNode *parent, int sourceId, void *context, u8 flags)
{
    EgoTgtsInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void ego_bg_val_init(ModelLight *light, EgoNode *parent)
{
    struct { ModelLight *light; EgoNode *parent; } m;
    m.light = light;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void ego_bg_val_start_fade(ModelLight *light, int mode, float step)
{
    struct { ModelLight *light; int mode; float step; } m;
    m.light = light;
    m.mode = mode;
    m.step = step;
    EgoBgVal_start_fade(&m);
}

static __inline__ void ego_bg_val_start_fade_with_threshold(ModelLight *light, int mode, float step, float value)
{
    struct { ModelLight *light; int mode; float step, value; } m;
    m.light = light;
    m.mode = mode;
    m.step = step;
    m.value = value;
    EgoBgVal_start_fade_with_threshold(&m);
}

void razzia_scene_task(EgoTaskCall *call)
{
    RazziaScene *o = call->context;
    EgoFloat4 direction;
    int flag;

retry:
    switch (o->state) {
    case 0:
        TkSetVibrateStream(7, 0, (struct AtelRumbleBank *)op_oef2_a_get(g_effect_oef2, 5, 0));

        ego_chr_init(&o->sandy, &g_scene_root, g_caster_id, 0);
        ego_tgts_init(&o->targets, &g_scene_root, g_caster_id, 0, 0);

        ego_vec_init(&o->sandyPosition, &g_scene_root);
        ego_chr_get_pos(&o->sandy, &o->sandyPosition.v);
        o->sandyPosition.v.w = 1.0f;
        sceVu0CopyVector(&o->startPosition, &o->sandyPosition.v);
        ego_vec_init(&o->sandyScale, &g_scene_root);
        ego_chr_get_scale(&o->sandy, &o->sandyScale.v);
        ego_ivec_init(&o->rotation, &g_scene_root);
        ego_chr_get_yaw16(&o->sandy, &o->rotation.v);
        ego_std_mat_init(&o->sandyTransform, &g_scene_root, &g_root_mat, &o->sandyPosition, &o->rotation, &o->sandyScale);

        ego_bone_mat_init(&o->lanceEnds[0], &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
        o->lanceEnds[0].chr = o->sandy.chr;
        o->lanceEnds[0].bone = 0x58;
        ego_bone_mat_init(&o->lanceEnds[1], &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
        o->lanceEnds[1].chr = o->sandy.chr;
        o->lanceEnds[1].bone = 0x8C;

        ego_vec_init(&o->targetPosition, &g_scene_root);
        ego_chr_get_optpos17_grounded(&o->targets.slots[0].character, &o->targetPosition.v,
                           ego_chr_is_flying(o->targets.slots[0].character.id) == 0);
        o->targetPosition.v.w = 1.0f;
        ego_vec_init(&o->targetScale, &g_scene_root);
        ego_chr_get_scale(&o->targets.slots[0].character, &o->targetScale.v);
        ego_std_mat_init(&o->targetTransform, &g_scene_root, &g_root_mat, &o->targetPosition, &o->rotation, &o->targetScale);

        sceVu0SubVector(&o->toTarget, &o->targetPosition.v, &o->sandyPosition.v);
        sceVu0Normalize(&direction, &o->toTarget);
        sceVu0ScaleVector(&direction, &direction, MsGetChrWidth(o->sandy.id) * 3.0f);
        sceVu0SubVector(&o->toTarget, &o->toTarget, &direction);

        ego_bg_val_init(&g_bg_light, &g_effect_root);
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
        ego_bg_val_start_fade(&g_bg_light, 0, 0.03f);

        ego_se_init(&o->sound, &g_scene_root, &g_root_mat, &o->sandyPosition, g_effect_oef2, 0);
        ego_se_start(&o->sound, 0);
        razzia_sandy_anim_start(&o->motion, &o->sandy);
        o->state = 10;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        razzia_lance_aura_start(&o->auras[0], &o->lanceEnds[0].base, 0);
        razzia_lance_aura_start(&o->auras[1], &o->lanceEnds[1].base, 1);
        o->timer = 45;
        o->motion.state = 0;
        o->state++;
        /* fallthrough */
    case 11:
        if (o->timer <= 0) {
            o->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        /* does the target fly? */
        flag = ego_chr_is_flying(o->targets.slots[0].character.id);
        razzia_lance_trail_start(&o->trails[0], &o->lanceEnds[0].base, 0);
        razzia_lance_trail_start(&o->trails[1], &o->lanceEnds[1].base, 1);
        razzia_slash_ring_start(&o->ring, &o->sandyTransform);
        razzia_slash_arc_start(&o->arcs[0], &o->sandyTransform, &o->targetPosition, 0, flag);
        razzia_slash_arc_start(&o->arcs[1], &o->sandyTransform, &o->targetPosition, 1, flag);
        razzia_target_hit_start(&o->hit, &o->targets.slots[0].character, &o->sandy, flag);
        o->motion.state = 10000;
        o->timer = 60;
        o->state++;
        /* fallthrough */
    case 31:
        if (o->timer <= 0) {
            o->state = 60;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 60:
        o->timer = 0;
        o->state = 61;
        /* fallthrough */
    case 61:
        if (o->timer <= 0) {
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.02f, 1.0f);
            o->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        flag = o->motion.state & 20000;
        if (flag) {
            ego_task_unlink(call->task);
        }
        break;
    }

    o->timer--;
    o->frame++;
}

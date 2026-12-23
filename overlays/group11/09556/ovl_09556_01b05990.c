#include "razzia.h"
#include "p8_particle_setup.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoVec D_01B00630;
extern EgoVec D_01B00660;
extern EgoIVec D_01B00690;
extern int D_01B00508;                  /* battle id of Sandy */
extern EgoFadeObj D_01B00930;           /* brightness of the background */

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

static __inline__ void ego_bg_val_init(EgoFadeObj *obj, EgoNode *parent)
{
    struct { EgoFadeObj *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void ego_bg_val_start_fade(EgoFadeObj *obj, int mode, float step)
{
    struct { EgoFadeObj *obj; int mode; float step; } m;
    m.obj = obj;
    m.mode = mode;
    m.step = step;
    EgoBgVal_start_fade(&m);
}

static __inline__ void ego_bg_val_start_fade_with_threshold(EgoFadeObj *obj, int mode, float step, float value)
{
    struct { EgoFadeObj *obj; int mode; float step, value; } m;
    m.obj = obj;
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
        TkSetVibrateStream(7, 0, (struct AtelRumbleBank *)op_oef2_a_get(D_01B00500, 5, 0));

        ego_chr_init(&o->sandy, &D_01B008E8, D_01B00508, 0);
        ego_tgts_init(&o->targets, &D_01B008E8, D_01B00508, 0, 0);

        ego_vec_init(&o->sandyPosition, &D_01B008E8);
        ego_chr_get_pos(&o->sandy, &o->sandyPosition.v);
        o->sandyPosition.v.w = 1.0f;
        sceVu0CopyVector(&o->startPosition, &o->sandyPosition.v);
        ego_vec_init(&o->sandyScale, &D_01B008E8);
        ego_chr_get_scale(&o->sandy, &o->sandyScale.v);
        ego_ivec_init(&o->rotation, &D_01B008E8);
        ego_chr_get_yaw16(&o->sandy, &o->rotation.v);
        ego_std_mat_init(&o->sandyTransform, &D_01B008E8, &D_01B006C0, &o->sandyPosition, &o->rotation, &o->sandyScale);

        ego_bone_mat_init(&o->lanceEnds[0], &D_01B008E8, &D_01B00630, &D_01B00690, &D_01B00660);
        o->lanceEnds[0].chr = o->sandy.chr;
        o->lanceEnds[0].bone = 0x58;
        ego_bone_mat_init(&o->lanceEnds[1], &D_01B008E8, &D_01B00630, &D_01B00690, &D_01B00660);
        o->lanceEnds[1].chr = o->sandy.chr;
        o->lanceEnds[1].bone = 0x8C;

        ego_vec_init(&o->targetPosition, &D_01B008E8);
        ego_chr_get_optpos17_grounded(&o->targets.slots[0].character, &o->targetPosition.v,
                           ego_chr_is_flying(o->targets.slots[0].character.id) == 0);
        o->targetPosition.v.w = 1.0f;
        ego_vec_init(&o->targetScale, &D_01B008E8);
        ego_chr_get_scale(&o->targets.slots[0].character, &o->targetScale.v);
        ego_std_mat_init(&o->targetTransform, &D_01B008E8, &D_01B006C0, &o->targetPosition, &o->rotation, &o->targetScale);

        sceVu0SubVector(&o->toTarget, &o->targetPosition.v, &o->sandyPosition.v);
        sceVu0Normalize(&direction, &o->toTarget);
        sceVu0ScaleVector(&direction, &direction, MsGetChrWidth(o->sandy.id) * 3.0f);
        sceVu0SubVector(&o->toTarget, &o->toTarget, &direction);

        ego_bg_val_init(&D_01B00930, &D_01B00908);
        D_01B00930.f60 = D_01B00930.f64 = D_01B00930.f68 = D_01B00930.f6C = 0.5f;
        D_01B00930.f30 = D_01B00930.f34 = D_01B00930.f38 = 0.5f;
        ego_bg_val_start_fade(&D_01B00930, 0, 0.03f);

        ego_se_init(&o->sound, &D_01B008E8, &D_01B006C0, &o->sandyPosition, D_01B00500, 0);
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
            D_01B00930.f60 = D_01B00930.f64 = D_01B00930.f68 = D_01B00930.f6C = 1.0f;
            D_01B00930.f30 = D_01B00930.f34 = D_01B00930.f38 = 1.0f;
            ego_bg_val_start_fade_with_threshold(&D_01B00930, 0, 0.02f, 1.0f);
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

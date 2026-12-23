#include "ffx/oef2.h"
struct Pool;
#include "ego_objects.h"
#include "p6_character_group.h"
#include "ovl_resident.h"

/* Jecht Beam: a beam from the eyes of the caster to the first target. */

/* Matrix that spans two points, see EgoMovMat_init. */
typedef struct BeamSpan {
    EgoStdMat base;             /* 0x000 */
    float blend;                /* 0x150 */
    int horizontal;             /* 0x154 */
    EgoVec *end;                /* 0x158 */
    u8 pad15C[4];
} BeamSpan;

/* Plays the motion of the caster. */
typedef struct BeamMotion {
    EgoTask task;
    int state;                  /* 0x18 20000: at the end */
} BeamMotion;

typedef struct JechtBeamScene {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int frames;
    int timer;                  /* 0x020 */
    u8 pad024[0xC];
    EgoTgts targets;            /* 0x030 */
    EgoChr caster;              /* 0x570 */
    EgoVec targetPosition;      /* 0x610 */
    EgoVec scale;               /* 0x640 */
    EgoVec hitScale;            /* 0x670 */
    SceneTranslation eyes;      /* 0x6A0 */
    u8 pad6F0[0x50];
    EgoBoneMat head;            /* 0x740 */
    BeamSpan beam;              /* 0x8A0 */
    BeamSpan hit;               /* 0xA00 */
    EgoNdPart beamPart;         /* 0xB60 */
    EgoNdPart hitPart;          /* 0xC60 */
    EgoSe beamSe;               /* 0xD60 */
    EgoSe hitSe;                /* 0xD98 */
    BeamMotion motion;          /* 0xDD0 */
} JechtBeamScene;

#if defined(__R5900__)
typedef char JechtBeamSceneLayout[
    offsetof(JechtBeamScene, caster) == 0x570 && offsetof(JechtBeamScene, head) == 0x740 &&
    offsetof(JechtBeamScene, beam) == 0x8A0 && offsetof(JechtBeamScene, motion) == 0xDD0 ? 1 : -1];
#endif

extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;          /* the caster */
extern u8 g_target_ids;           /* the target */
extern EgoVec g_root_pos;       /* default position */
extern EgoVec g_ego_unit_scale;       /* default scale */
extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern ModelLight g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern int MsGetMotionNum(int);

extern void EgoTgts_init(void *);
extern void EgoMovMat_init(void *);
extern void EgoTgts_restore(void *);
extern void EgoTgts_detach(void *);
extern void jecht_beam_motion_start(BeamMotion *, EgoChr *);

static __inline__ void ego_tgts_init(EgoTgts *targets, EgoNode *parent, int sourceId, int context, u8 flags)
{
    EgoTgtsInit m;
    m.group = targets;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void ego_tgts_restore(EgoTgts *targets)
{
    EgoTgts *m = targets;
    EgoTgts_restore(&m);
}

static __inline__ void ego_tgts_detach(EgoTgts *targets)
{
    EgoTgts *m = targets;
    EgoTgts_detach(&m);
}

static __inline__ void ego_mov_mat_init(BeamSpan *span, EgoNode *parent, EgoVec *position, EgoVec *scale, EgoVec *end)
{
    struct { BeamSpan *span; EgoNode *parent; EgoVec *position, *scale, *end; } m;
    m.span = span;
    m.parent = parent;
    m.position = position;
    m.scale = scale;
    m.end = end;
    EgoMovMat_init(&m);
}

void jecht_beam_scene_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */
    JechtBeamScene *scene = call->context;

top:
    switch (scene->state) {
    case 0:
        ego_chr_init(&scene->caster, &g_scene_root, g_caster_id, 0);
        ego_tgts_init(&scene->targets, &g_scene_root, g_caster_id, 0, 0);
        ego_vec_init(&scene->targetPosition, &g_scene_root);
        ego_chr_get_optpos17(&scene->targets.slots[0].character, &scene->targetPosition.v);
        ego_bone_mat_init(&scene->head, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
        scene->head.chr = scene->caster.chr;
        scene->head.bone = 12;
        ego_rt_pos2_init(&scene->eyes, &g_scene_root, &scene->head.base);
        if (MsGetMotionNum(g_caster_id) == 0x7A) {
            scene->eyes.translation[0] = 1.0f;
            scene->eyes.translation[1] = -0.2f;
            scene->eyes.translation[2] = 1.0f;
        } else {
            scene->eyes.translation[0] = 1.25f;
            scene->eyes.translation[1] = -0.2f;
            scene->eyes.translation[2] = -0.4f;
        }
        ego_vec_init(&scene->scale, &g_scene_root);
        scene->scale.v.z = scene->scale.v.y = scene->scale.v.x = 1.0f;
        scene->scale.v.w = 0.15f;
        ego_mov_mat_init(&scene->beam, &g_scene_root, &scene->eyes.node, &scene->scale, &scene->targetPosition);
        ego_part_init(&scene->beamPart, &g_effect_root, &scene->beam.base, g_particle_cfg, &g_particle_heap_mgr, 1);
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
        ego_bg_val_start_fade(&g_bg_light, 0, 0.025f);
        ego_se_init(&scene->beamSe, &g_scene_root, &g_root_mat, &scene->eyes.node, g_effect_oef2, 0);
        ego_se_start(&scene->beamSe, 0);
        jecht_beam_motion_start(&scene->motion, &scene->caster);
        scene->state = 10;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10:
        scene->timer = 25;
        scene->state = 11;
    case 11:
        if (scene->timer > 0) {
            break;
        }
        ego_vec_init(&scene->hitScale, &g_scene_root);
        scene->hitScale.v.z = scene->hitScale.v.y = scene->hitScale.v.x = 1.0f;
        scene->hitScale.v.w = 2.0400002f;
        ego_mov_mat_init(&scene->hit, &g_scene_root, &scene->targetPosition, &scene->hitScale, &scene->eyes.node);
        ego_part_init(&scene->hitPart, &g_effect_root, &scene->hit.base, g_particle_cfg, &g_particle_heap_mgr, 0);
        MsSetDamage(g_caster_id, g_target_ids, 0);
        ego_se_init(&scene->hitSe, &g_scene_root, &g_root_mat, &scene->targetPosition, g_effect_oef2, 1);
        ego_se_start(&scene->hitSe, 0);
        g_bg_light.currentAmbient[0] = g_bg_light.currentAmbient[1] = g_bg_light.currentAmbient[3] = 0.0f;
        g_bg_light.currentColor[0] = g_bg_light.currentColor[1] = 0.0f;
        g_bg_light.currentColor[2] = g_bg_light.currentAmbient[2] = 0.1f;
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
        ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.015f, 1.0f);
        scene->state = 10000;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        if (scene->motion.state == 20000) {
            ego_tgts_restore(&scene->targets);
            ego_tgts_detach(&scene->targets);
            ego_chr_detach(&scene->caster);
            ego_chr_restore(&scene->caster);
            ego_task_unlink(call->task);
        }
        break;
    }

    scene->timer--;
    scene->frames++;
}

/* Effect 09423 (Banish): one task that runs the whole scene on the first target. It dims the light of the battle map
 * and starts a first particle effect with sound at the target, waits for the motions of the target, then starts the
 * second effect with sound and brings the light back. At the end the target fades out until it is invisible.
 * banish_init in effect_init.c starts the task. */
#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"
#include "shared/battle/resident_api.h"

typedef struct {
    u8 pad00[24];
    u32 state;
    u8 pad1c[16];
    int frame;
} BanishScene;

/* Angle of a character plus an offset. */
typedef struct {
    EgoIVec base;
    int offset;                 /* 0x30: 0x10000 = full turn */
    u8 chrId;                   /* 0x34 */
    u8 pad35[11];
} ChrAngle;

/* The scene stores the character at 0x34; EgoChrScl of shared/ego/task_and_control_init.h has it at 0x40. */
typedef struct {
    EgoVec base;
    u8 pad30[4];
    u8 chrId;                   /* 0x34 */
    u8 pad35[0x1B];
} ChrScale;

/* Position that follows a character. */
typedef struct {
    EgoVec base;
    EgoFloat4 offset;           /* 0x30 */
    int bone;                   /* 0x40 */
    u8 mode;                    /* 0x44 */
    u8 pad45[11];
} ChrFollowPos;

/* Another vector times a factor. */
typedef struct {
    EgoVec base;
    EgoFloat4 factor;           /* 0x30 */
    EgoVec *source;             /* 0x40 */
    u8 pad44[12];
} MulVec;

extern void EgoChr_get_center_pos_thunk(void *);
extern void EgoChrPos2_init(void *);
extern void EgoMulVec_init(void *);

extern int g_effect_id;
extern u8 g_caster_id;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoNode g_scene_root;        /* parent of the transforms */
extern EgoNode g_effect_root;       /* parent of the drawn objects */
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern ModelLight g_bg_val;
extern EgoTgts g_target_group;
extern ChrAngle g_caster_back_angle;
extern ChrScale g_chr_scale;
extern MulVec g_ground_part_scale;
extern ChrFollowPos g_ground_part_pos;
extern EgoVec g_center_part_vecs[2];    /* position, scale */
extern EgoStdMat g_ground_part_mat, g_center_part_mat;
extern EgoNdPart g_ground_part, g_center_part;
extern EgoSe g_center_se, g_ground_se;

static __inline__ void chr_get_center_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos_thunk(&m);
}

static __inline__ void chr_follow_pos_init(ChrFollowPos *position, EgoNode *parent, EgoChr *chr)
{
    struct { ChrFollowPos *position; EgoNode *parent; EgoChr *chr; } m;
    m.position = position;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void mul_vec_init(MulVec *vec, EgoNode *parent, EgoVec *source)
{
    struct { MulVec *vec; EgoNode *parent; EgoVec *source; } m;
    m.vec = vec;
    m.parent = parent;
    m.source = source;
    EgoMulVec_init(&m);
}

void banish_scene_task(EgoTaskCall *call) {
    BanishScene *scene = call->context;

retry:
    switch (scene->state) {
    case 0: {
        EgoTgts *targets = &g_target_group;
        EgoNode *root = &g_scene_root;
        ChrAngle *angle = &g_caster_back_angle;
        ChrScale *chrScale = &g_chr_scale;
        ego_tgts_init(targets, root, g_effect_id, 0, 1);
        ego_chr_ang_init((EgoChrAng *)angle, root);
        angle->offset = 0x8000;
        angle->chrId = g_caster_id;
        ego_chr_scl_init((EgoChrScl *)chrScale, root);
        chrScale->chrId = g_caster_id;
        ego_bg_val_init(&g_bg_val, &g_effect_root);
        scene->state = 10;
        break;
    }

    case 10: {
        EgoVec *position = &g_center_part_vecs[0];
        EgoNode *root = &g_scene_root;
        EgoTgts *targets = &g_target_group;
        EgoStdMat *matrix = &g_center_part_mat;
        EgoNdPart *part = &g_center_part;
        ChrAngle *angle = &g_caster_back_angle;
        EgoVec *scale = &g_center_part_vecs[1];
        ego_vec_init(position, root);
        chr_get_center_pos(&targets->chrs[0], &position->v);
        ego_vec_init(scale, root);
        scale->v.x = 1.0f;
        scale->v.y = 1.0f;
        scale->v.z = 1.0f;
        scale->v.w = 2.3f;
        ego_std_mat_init(matrix, root, &g_root_mat, position, &angle->base, scale);
        matrix->order = 1;
        ego_part_init(part, &g_effect_root, matrix, g_particle_cfg, &g_particle_heap_mgr, 0);
        MsEffectSetMotion(targets->chrs[0].id, 64);
        ego_se_init(&g_center_se, root, matrix, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_center_se, 0);
        {
            ModelLight *light = &g_bg_val;
            light->factors[3] = 0.1f;
            light->factors[2] = 0.1f;
            light->factors[1] = 0.1f;
            light->factors[0] = 0.1f;
            light->color[2] = 0.1f;
            light->color[1] = 0.1f;
            light->color[0] = 0.1f;
            ego_bg_val_start_fade(light, 0, 0.07f);
        }
        scene->state += 1;
        break;
    }

    case 11:
        if (MsEffectCheckMotion(g_target_group.chrs[0].id) != 0) {
            scene->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        MsEffectSetMotion(g_target_group.chrs[0].id, 24);
        scene->state += 1;
        break;

    case 21: {
        EgoTgts *targets = &g_target_group;
        if (MsEffectCheckMotion(targets->chrs[0].id) == 0) {
            break;
        }
        {
            ChrFollowPos *position = &g_ground_part_pos;
            EgoNode *root = &g_scene_root;
            EgoStdMat *matrix = &g_ground_part_mat;
            MulVec *scale = &g_ground_part_scale;
            ChrScale *chrScale = &g_chr_scale;
            EgoNdPart *part = &g_ground_part;
            chr_follow_pos_init(position, root, &targets->chrs[0]);
            position->mode = 6;
            position->offset.y = -0.1f;
            mul_vec_init(scale, root, &chrScale->base);
            scale->factor.y = 1.2f;
            scale->factor.w = 0.1f;
            ego_std_mat_init(matrix, root, &g_root_mat, &position->base, &g_root_rot, &scale->base);
            matrix->order = 1;
            ego_part_init(part, &g_effect_root, matrix, g_particle_cfg, &g_particle_heap_mgr, 1);
            MsEffectSetMotion(targets->chrs[0].id, 25);
            ego_se_init(&g_ground_se, root, matrix, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(&g_ground_se, 0);
            {
                ModelLight *light = &g_bg_val;
                light->factors[3] = 1.0f;
                light->factors[2] = 1.0f;
                light->factors[1] = 1.0f;
                light->factors[0] = 1.0f;
                light->color[2] = 1.0f;
                light->color[1] = 1.0f;
                light->color[0] = 1.0f;
                ego_bg_val_start_fade_with_threshold(light, 0, 0.02f, 1.0f);
            }
            scene->frame = 0;
            scene->state += 1;
            break;
        }
    }

    case 22:
        if (scene->frame < 30) {
            break;
        }
        ego_chr_set_transparent(&g_target_group.chrs[0], 0.0f, 20);
        scene->frame = 0;
        scene->state += 1;
        break;

    case 23:
        if (scene->frame < 30) {
            break;
        }
        scene->state = 10000;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    scene->frame += 1;
}

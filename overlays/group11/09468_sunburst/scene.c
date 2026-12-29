/* Effect 09468 (Sunburst; also the item Dark Matter): the task that drives the scene. It gives the camera the center
 * of the targets, fades the map to black, starts the particles there and makes every character that is not a target
 * transparent. The damage comes near the end, together with the return of the hidden characters; then the map gets
 * its light back. The other files are the particle node class EgoWotPart. */
/* Scene task of Sunburst. It starts the target group, centres the
 * camera on the selected targets, darkens the map, hides every battle character that
 * is not a target, plays the second sound and brings the light of the map back.
 */
#include "particle_node.h"
#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoTask task;
    u32 state;
    int frame;
    u8 pad20[8];
    u16 hidden[32], hiddenCount; /* 0x28; battle characters that are not targets */
    EgoSe sounds[2];            /* 0x6C */
} SunburstScene;

extern EgoTgts g_target_group;
extern int g_effect_id, g_caster_id, g_target_count;
extern u8 g_target_ids[];
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root, g_effect_root;
extern EgoStdMat g_wot_part_mat;
extern EgoWotPart g_wot_part;
extern struct HeapMgr g_particle_heap_mgr;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoPartRes *g_particle_cfg;
extern float g_root_pos_vec[];
extern EgoVec g_center_pos_scale_vecs[2];       /* centre of the targets, scale of the particle */
extern float g_center_pos_vec[];                /* g_center_pos_scale_vecs[0].v */
extern ModelLight g_bg_light;
extern void op_wot_triger(int);
extern s32 Sg_EnFocus(int);
extern s8 MsEffectGetTargetFlag(unsigned char);
extern u8 *MsGetBattleList(int, int *);
extern int MsSetChrTransparent(int id, float f, int b);
extern void EgoWotPart_init(void *);

static __inline__ void ego_wot_part_init(EgoWotPart *part, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res,
                                         struct HeapMgr *heap, int index)
{
    EgoWotPartInit m;
    m.part = part;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.index = index;
    EgoWotPart_init(&m);
}

/* Like ego_vec_init, but the parent is stored first. */
static __inline__ void ego_vec_init_parent_first(EgoVec *vec, EgoNode *parent)
{
    struct { EgoVec *vec; EgoNode *parent; } m;
    m.parent = parent;
    m.vec = vec;
    EgoVec_init(&m);
}

static __inline__ void light_set_target(ModelLight *light, float level)
{
    light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = level;
    light->color[0] = light->color[1] = light->color[2] = level;
}

#define SHARED_FN calc_center
#define SHARED_S1 g_root_pos_vec
#define SHARED_S2 g_target_count
#define SHARED_S3 g_target_ids
#include "shared/target/target_center_from_origin.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

/* Hides a battle character that is not a target, and remembers it for the end of the scene. */
static __inline__ void hide_other(SunburstScene *scene, EgoTgts *targets, u8 *id)
{
    int j;

    for (j = 0; j < targets->count; j++) {
        if (targets->chrs[j].id == *id) {
            return;
        }
    }
    MsSetChrTransparent(*id, 0.0f, 25);
    scene->hidden[scene->hiddenCount] = *id;
    scene->hiddenCount++;
}

void sunburst_scene_task(EgoTaskCall *call)
{
    EgoTgts *targets = &g_target_group;
    SunburstScene *scene = call->context;
    int i;
dispatch:
    switch (scene->state) {
    case 0: {
        EgoVec *center;

        op_wot_triger(1);
        Sg_EnFocus(0);
        center = &g_center_pos_scale_vecs[0];
        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
        ego_vec_init_parent_first(center, &g_scene_root);
        calc_center(g_center_pos_vec);
        g_center_pos_scale_vecs[0].v.y -= 10.0f;
        MsEffectSetCameraBufFloat(0, g_center_pos_scale_vecs[0].v.x);
        MsEffectSetCameraBufFloat(1, g_center_pos_scale_vecs[0].v.y);
        MsEffectSetCameraBufFloat(2, g_center_pos_scale_vecs[0].v.z);
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        g_bg_light.currentColor[0] = g_bg_light.currentColor[1] = g_bg_light.currentColor[2] = g_bg_light.currentColor[3] =
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = g_bg_light.color[3] = 1.0f;
        ego_se_init(&scene->sounds[0], &g_scene_root, &g_root_mat, &g_center_pos_scale_vecs[0], g_effect_oef2, 0);
        ego_se_start(&scene->sounds[0], 0);
        scene->state = 70;
    }
        /* fallthrough */
    case 70: {
        EgoWotPart *part = &g_wot_part;
        EgoVec *scale = &g_center_pos_scale_vecs[1];

        ego_vec_init(scale, &g_scene_root);
        scale->v.x = 1.0f;
        scale->v.y = 1.0f;
        scale->v.z = 1.0f;
        scale->v.w = 0.56f;
        ego_std_mat_init(&g_wot_part_mat, &g_scene_root, &g_root_mat, &g_center_pos_scale_vecs[0], &g_root_rot, scale);
        ego_wot_part_init(part, &g_effect_root, &g_wot_part_mat, g_particle_cfg, &g_particle_heap_mgr, 0);
        light_set_target(&g_bg_light, 0.0f);
        ego_bg_val_start_fade(&g_bg_light, 0, 0.0133333337f);
        scene->state++;
        scene->frame = 0;
        break;
    }
    case 71:
        if (scene->frame >= 50) {
            int listCount;
            u8 *list;
            int k;
            scene->hiddenCount = 0;
            list = MsGetBattleList(16, &listCount);
            for (k = 0; k < listCount; k++, list++) {
                hide_other(scene, targets, list);
            }
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 72:
        if (scene->frame >= 4) {
            scene->state = 80;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 80:
        scene->state = 81;
        scene->frame = 0;
        break;
    case 81:
        if (scene->frame >= 82) {
            ego_se_init(&scene->sounds[1], &g_scene_root, &g_root_mat, &g_center_pos_scale_vecs[0], g_effect_oef2, 1);
            ego_se_start(&scene->sounds[1], 0);
            scene->state = 60;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 60:
        scene->state = 61;
        scene->frame = 0;
        break;
    case 61:
        if (scene->frame >= 80) {
            for (i = 0; i < scene->hiddenCount; i++)
                MsSetChrTransparent(scene->hidden[i], 1.0f, 15);
            MsSetDamage(g_caster_id, -5, 0);
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 62:
        if (scene->frame >= 15) {
            light_set_target(&g_bg_light, 1.0f);
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);
            scene->state = 10000;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        op_wot_triger(0);
        ego_task_unlink(call->task);
        break;
    }
    scene->frame++;
}

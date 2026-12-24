/* Sunburst scene controller at 0x01B01CA8. It starts the target group and camera, centres the
 * camera target on the selected targets, fades in, hides every battle character that
 * is not a target, runs the second effect wave and fades back out.
 */
#include "vector_ops.h"
#include "ego_objects.h"
#include "ego_tgts.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int frame;
    u8 pad20[8];
    u16 hidden[32], hiddenCount;
    u8 pad6a[2];
    EgoSe first, second;
} SunburstScene;

/* Particle of the wot renderer, see ovl_09468_node.h. */
typedef struct EgoWotPart EgoWotPart;

extern EgoTgts g_target_group;
extern int g_effect_id, g_caster_id, g_target_count;
extern u8 g_target_ids[];
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat, g_wot_part_mat;
extern EgoNode g_scene_root, g_effect_root;
extern EgoWotPart g_wot_part;
extern struct HeapMgr g_particle_heap_mgr;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoPartRes *g_particle_cfg;
extern float g_root_pos_vec[], g_center_pos_vec[];
extern EgoVec g_center_pos_scale_vecs[2];   /* camera target, scale of the particle */
extern ModelLight g_bg_light;
extern void Sg_EnFocus(int);
extern int MsSetChrTransparent(int id, float f, int b);
extern void EgoWotPart_init(void *);

static __inline__ void ego_wot_part_init(EgoWotPart *part, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res,
                                         struct HeapMgr *heap, int index)
{
    struct { EgoWotPart *part; EgoNode *parent; EgoStdMat *transform; EgoPartRes *res; struct HeapMgr *heap; int index; } m;
    m.part = part;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.index = index;
    EgoWotPart_init(&m);
}

/* ego_vec_init with the two stores the other way round, as the first call of retail has them. */
static __inline__ void camera_target_init(EgoVec *vec, EgoNode *parent)
{
    struct { EgoVec *vec; EgoNode *parent; } m;
    m.parent = parent;
    m.vec = vec;
    EgoVec_init(&m);
}

static __inline__ void fade_in(ModelLight *light, float rate, float value)
{
    light->factors[3] = value;
    light->factors[2] = value;
    light->factors[1] = value;
    light->factors[0] = value;
    light->color[2] = value;
    light->color[1] = value;
    light->color[0] = value;
    ego_bg_val_start_fade(light, 0, rate);
}

static __inline__ void fade_out(ModelLight *light, float rate, float value)
{
    light->factors[3] = value;
    light->factors[2] = value;
    light->factors[1] = value;
    light->factors[0] = value;
    light->color[2] = value;
    light->color[1] = value;
    light->color[0] = value;
    ego_bg_val_start_fade_with_threshold(light, 0, rate, value);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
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
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, pos);
    dst[3] = 1.0f;
}

/* Hides a battle character that is not a target, and remembers it for the end of the scene. */
static __inline__ void hide_other(SunburstScene *scene, EgoTgts *group, u8 *id)
{
    int j;

    for (j = 0; j < group->count; j++) {
        if (group->chrs[j].id == *id) {
            return;
        }
    }
    MsSetChrTransparent(*id, 0.0f, 25);
    scene->hidden[scene->hiddenCount] = *id;
    scene->hiddenCount++;
}

void sunburst_scene_task(EgoTaskCall *task)
{
    EgoTgts *group = &g_target_group;
    SunburstScene *scene = task->context;
    int i;
dispatch:
    switch (scene->state) {
    case 0: {
        /* The camera's address is taken before the group setup, so it stays in a saved
           across EgoTgts_init. */
        EgoVec *camera;

        op_wot_triger(1);
        Sg_EnFocus(0);
        camera = g_center_pos_scale_vecs;
        ego_tgts_init(group, &g_scene_root, g_effect_id, 0, 1);
        camera_target_init(camera, &g_scene_root);
        calc_center(g_center_pos_vec);
        g_center_pos_scale_vecs[0].v.y -= 10;
        MsEffectSetCameraBufFloat(0, g_center_pos_scale_vecs[0].v.x);
        MsEffectSetCameraBufFloat(1, g_center_pos_scale_vecs[0].v.y);
        MsEffectSetCameraBufFloat(2, g_center_pos_scale_vecs[0].v.z);
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        g_bg_light.color[3] = 1;
        g_bg_light.color[2] = 1;
        g_bg_light.color[1] = 1;
        g_bg_light.color[0] = 1;
        g_bg_light.currentColor[3] = 1;
        g_bg_light.currentColor[2] = 1;
        g_bg_light.currentColor[1] = 1;
        g_bg_light.currentColor[0] = 1;
        ego_se_init(&scene->first, &g_scene_root, &g_root_mat, &g_center_pos_scale_vecs[0], g_effect_oef2, 0);
        ego_se_start(&scene->first, 0);
        scene->state = 70;
    }
    case 70: {
        /* The chain effect's address is taken before the trail setup, so it stays in a
           saved across EgoStdMat_init. */
        EgoWotPart *chain = &g_wot_part;
        EgoVec *scale = &g_center_pos_scale_vecs[1];

        ego_vec_init(scale, &g_scene_root);
        scale->v.x = 1;
        scale->v.y = 1;
        scale->v.z = 1;
        scale->v.w = 0.56f;
        ego_std_mat_init(&g_wot_part_mat, &g_scene_root, &g_root_mat, &g_center_pos_scale_vecs[0], &g_root_rot,
                         scale);
        ego_wot_part_init(chain, &g_effect_root, &g_wot_part_mat, g_particle_cfg, &g_particle_heap_mgr, 0);
        fade_in(&g_bg_light, 0.0133333337f, 0);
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
                hide_other(scene, group, list);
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
            ego_se_init(&scene->second, &g_scene_root, &g_root_mat, &g_center_pos_scale_vecs[0], g_effect_oef2, 1);
            ego_se_start(&scene->second, 0);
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
            fade_out(&g_bg_light, 0.05f, 1);
            scene->state = 10000;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        op_wot_triger(0);
        ego_task_unlink(task->task);
        break;
    }
    scene->frame++;
}

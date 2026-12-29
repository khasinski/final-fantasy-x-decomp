#include "shared/ego/task_and_control_init.h"
#include "shared/light/model_light_fade.h"

extern void ego_strike_damage_task(EgoTaskCall *);
extern void EgoBgVal_init(void *msg);
extern void EgoBgVal_start_fade(void *msg);

extern EgoTaskTag g_task_tag;
extern EgoChr g_target_ego_chr;
extern u8 g_target_ids;
extern EgoNode g_scene_root;
extern EgoStdMat g_root_mat;
extern EgoIVec g_effect_rot;
extern EgoPartRes *g_particle_cfg;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoSe g_scene_ses[2];
extern EgoVec g_root_pos;
extern ModelLight g_bg_light;

typedef struct {
    EgoTask task;           /* 0x000 */
    u8 pad18[8];
    EgoNdPart particle;     /* 0x020 */
    EgoVec scale;           /* 0x120 */
    EgoVec position;        /* 0x150 */
    EgoStdMat transform;    /* 0x180 */
    int frame;              /* 0x2D0 */
    u16 state;              /* 0x2D4 */
} ElementalStrike;

static __inline__ void init_background_light(ModelLight *light, EgoNode *parent) {
    struct {
        ModelLight *light;
        EgoNode *parent;
    } m;
    m.light = light;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void call_EgoBgVal_start_fade(ModelLight *light, int mode, float speed) {
    struct {
        ModelLight *light;
        int mode;
        float speed;
    } m;
    m.light = light;
    m.mode = mode;
    m.speed = speed;
    EgoBgVal_start_fade(&m);
}

void elemental_spell_ego_scene_init(ElementalStrike *strike) {
    ego_task_init(&strike->task, ego_strike_damage_task, strike);
    ego_task_push_back(&g_task_tag, &strike->task);

    strike->frame = 0;
    strike->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

#ifdef SPELL_POSITION_BEFORE_INIT
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &strike->position.v, 0);
#endif

    ego_vec_init(&strike->position, &g_scene_root);

#if !defined(SPELL_POSITION_AFTER_MATRIX) && !defined(SPELL_POSITION_BEFORE_INIT)
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &strike->position.v, 0);
#endif

    ego_vec_init(&strike->scale, &g_scene_root);
    strike->scale.v.x = 1.0f;
    strike->scale.v.y = 1.0f;
    strike->scale.v.z = 1.0f;
    strike->scale.v.w = SPELL_PARTICLE_SCALE;
    ego_std_mat_init(
        &strike->transform, &g_scene_root, &g_root_mat,
        &strike->position, &g_effect_rot, &strike->scale
    );

#ifdef SPELL_POSITION_AFTER_MATRIX
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &strike->position.v, 0);
#endif

    ego_part_init(
        &strike->particle, &g_effect_root, &strike->transform,
        g_particle_cfg, &g_particle_heap_mgr, 0
    );

#ifdef SPELL_ONE_SOUND
    ego_se_init(&g_scene_ses[0], &g_scene_root, &strike->transform, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);
#else
    ego_se_init(&g_scene_ses[0], &g_scene_root, &strike->transform, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &strike->transform, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);
#endif

#ifdef SPELL_DIMS_BACKGROUND
    init_background_light(&g_bg_light, &g_effect_root);

    g_bg_light.factors[3] = 0.5f;
    g_bg_light.factors[2] = 0.5f;
    g_bg_light.factors[1] = 0.5f;
    g_bg_light.factors[0] = 0.5f;
    g_bg_light.color[2] = 0.5f;
    g_bg_light.color[1] = 0.5f;
    g_bg_light.color[0] = 0.5f;

    call_EgoBgVal_start_fade(&g_bg_light, 0, 0.1f);
#endif
}

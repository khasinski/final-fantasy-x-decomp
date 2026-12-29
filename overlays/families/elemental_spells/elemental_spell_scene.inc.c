#include "shared/ego/task_and_control_init.h"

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
extern u8 g_bg_light[];

typedef struct {
    EgoTask task;           /* 0x000 */
    u8 pad18[8];
    EgoNdPart b20;          /* 0x020 */
    EgoVec b120;            /* 0x120 (v at 0x140..0x14C) */
    EgoVec b150;            /* 0x150 (v at 0x170..0x17C) */
    EgoStdMat b180;         /* 0x180 */
    int w2D0;               /* 0x2D0 */
    u16 h2D4;               /* 0x2D4 */
} Ovl9130Eff;

static __inline__ void init_background_light(void *obj, EgoNode *parent) {
    struct {
        void *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void call_EgoBgVal_start_fade(void *obj, int mode, float speed) {
    struct {
        void *obj;
        int mode;
        float speed;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.speed = speed;
    EgoBgVal_start_fade(&m);
}

void OVL_9130_FUNC(Ovl9130Eff *eff) {
    ego_task_init(&eff->task, ego_strike_damage_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

#ifdef OVL_9130_2FB8_EARLY
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->b150.v, 0);
#endif

    ego_vec_init(&eff->b150, &g_scene_root);

#if !defined(OVL_9130_2FB8_AFTER) && !defined(OVL_9130_2FB8_EARLY)
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->b150.v, 0);
#endif

    ego_vec_init(&eff->b120, &g_scene_root);
    eff->b120.v.x = 1.0f;
    eff->b120.v.y = 1.0f;
    eff->b120.v.z = 1.0f;
    eff->b120.v.w = OVL_9130_F1;
    ego_std_mat_init(
        &eff->b180, &g_scene_root, &g_root_mat,
        &eff->b150, &g_effect_rot, &eff->b120
    );

#ifdef OVL_9130_2FB8_AFTER
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->b150.v, 0);
#endif

    ego_part_init(
        &eff->b20, &g_effect_root, &eff->b180,
        g_particle_cfg, &g_particle_heap_mgr, 0
    );

#ifdef OVL_9130_SINGLE_AD10
    ego_se_init(&g_scene_ses[0], &g_scene_root, &eff->b180, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);
#else
    ego_se_init(&g_scene_ses[0], &g_scene_root, &eff->b180, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &eff->b180, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);
#endif

#ifdef OVL_9130_HAS_TAIL
    init_background_light(g_bg_light, &g_effect_root);

    *(float *)(g_bg_light + 108) = 0.5f;
    *(float *)(g_bg_light + 104) = 0.5f;
    *(float *)(g_bg_light + 100) = 0.5f;
    *(float *)(g_bg_light + 96) = 0.5f;
    *(float *)(g_bg_light + 56) = 0.5f;
    *(float *)(g_bg_light + 52) = 0.5f;
    *(float *)(g_bg_light + 48) = 0.5f;

    call_EgoBgVal_start_fade(g_bg_light, 0, 0.1f);
#endif
}

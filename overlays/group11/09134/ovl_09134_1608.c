#include "ego_init.h"

extern void firaga_task(EgoTaskCall *);
extern void EgoBgVal_init(void *msg);
extern void EgoBgVal_start_fade(void *msg);

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9130Light;

extern EgoTaskTag g_task_tag;
extern EgoChr g_target_ego_chr;
extern u8 g_target_ids;
extern EgoNode g_scene_root;
extern EgoStdMat g_root_mat;
extern EgoIVec g_target_ang;
extern EgoPartRes *g_particle_cfg;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoSe g_scene_ses[2];
extern Ovl9130Light g_bg_light;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9130Eff;

static __inline__ void init_bg(Ovl9130Light *obj, EgoNode *parent) {
    struct { Ovl9130Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    EgoBgVal_init(&m);
}
static __inline__ void fade_bg(Ovl9130Light *obj, int mode, float rate) {
    struct { Ovl9130Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void firaga_start(Ovl9130Eff *eff) {
    ego_task_init(&eff->task, firaga_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&eff->pos, &g_scene_root);
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->pos.v, 0);

    ego_vec_init(&eff->scl, &g_scene_root);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 0.9f;
    ego_std_mat_init(&eff->mat, &g_scene_root, &g_root_mat, &eff->pos, &g_target_ang, &eff->scl);

    ego_part_init(&eff->part, &g_effect_root, &eff->mat, g_particle_cfg, &g_particle_heap_mgr, 0);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &eff->mat, &eff->pos, g_effect_oef2, 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &eff->mat, &eff->pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    init_bg(&g_bg_light, &g_effect_root);

    g_bg_light.f30 = g_bg_light.f60 = 0.5f;
    g_bg_light.f38 = g_bg_light.f64 = g_bg_light.f68 = g_bg_light.f6C = 1.0f / 3.0f;
    g_bg_light.f34 = 1.0f / 3.0f;
    fade_bg(&g_bg_light, 0, 0.1f);
}

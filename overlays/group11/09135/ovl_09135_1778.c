#include "ego_init.h"
#include "externs.h"

extern void firaga_uw_task(EgoTaskCall *);
extern void EgoBgVal_init(void *msg);
extern void EgoBgVal_start_fade(void *msg);

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9135Light;

extern EgoChr g_target_ego_chr;
extern EgoNode g_scene_root;
extern EgoIVec g_target_ang;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_ovl_mgr;
extern EgoSe g_scene_ses[2];
extern Ovl9135Light g_ovl_light;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9135Eff;

static __inline__ void init_bg(Ovl9135Light *obj, EgoNode *parent) {
    struct { Ovl9135Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    EgoBgVal_init(&m);
}
static __inline__ void fade_bg(Ovl9135Light *obj, int mode, float rate) {
    struct { Ovl9135Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void firaga_uw_start(Ovl9135Eff *eff) {
    ego_task_init(&eff->task, firaga_uw_task, eff);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &eff->task);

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
    ego_std_mat_init(&eff->mat, &g_scene_root, (EgoStdMat *)g_root_mat, &eff->pos, &g_target_ang, &eff->scl);

    ego_part_init(&eff->part, (EgoNode *)g_effect_root, &eff->mat, g_particle_cfg, &g_ovl_mgr, 0);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &eff->mat, &eff->pos, (struct Oef2Hdr *)g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &eff->mat, &eff->pos, (struct Oef2Hdr *)g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    init_bg(&g_ovl_light, (EgoNode *)g_effect_root);

    g_ovl_light.f30 = g_ovl_light.f60 = 0.5f;
    g_ovl_light.f38 = g_ovl_light.f64 = g_ovl_light.f68 = g_ovl_light.f6C = 1.0f / 3.0f;
    g_ovl_light.f34 = 1.0f / 3.0f;
    fade_bg(&g_ovl_light, 0, 0.1f);
}

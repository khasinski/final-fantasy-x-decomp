/* EE Battle-Effect Overlay: group 0x11, file 09127 (shared by 9127, 9130, 9131)
 * .text: 0x01B01770..0x01B019E4 (1 function, 628B).
 */
#include "ego_init.h"
#include "externs.h"

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec scl;         /* 0x120 */
    EgoVec pos;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    float f2D0;         /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9127Eff;

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9127ObjC30;

extern EgoVec g_root_pos;
extern EgoNode g_scene_root;
extern EgoIVec g_target_ang;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;
extern Ovl9127ObjC30 g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void fira_uw_task(EgoTaskCall *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_bg(Ovl9127ObjC30 *obj, EgoNode *parent) {
    struct { Ovl9127ObjC30 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    EgoBgVal_init(&m);
}
static __inline__ void fade_bg(Ovl9127ObjC30 *obj, int mode, float rate) {
    struct { Ovl9127ObjC30 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void fira_uw_start(Ovl9127Eff *eff)
{
    ego_task_init(&eff->task, fira_uw_task, eff);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &eff->task);

    eff->f2D0 = 0.0f;
    eff->h2D4 = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&eff->pos, &g_scene_root);
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->pos.v, 0);

    ego_vec_init(&eff->scl, &g_scene_root);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.0f;
    ego_std_mat_init(&eff->mat, &g_scene_root, (EgoStdMat *)g_root_mat, &eff->pos, &g_target_ang, &eff->scl);

    ego_part_init(&eff->part, (EgoNode *)g_effect_root, &eff->mat, g_particle_cfg, &g_particle_heap_mgr, 3);

    ego_se_init(&g_scene_ses[0], &g_scene_root, (EgoStdMat *)g_target_mat, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, (EgoStdMat *)g_target_mat, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    init_bg(&g_bg_light, (EgoNode *)g_effect_root);

    g_bg_light.f60 = g_bg_light.f64 = g_bg_light.f68 = g_bg_light.f6C = 0.5f;
    g_bg_light.f34 = g_bg_light.f38 = 0.5f;
    g_bg_light.f30 = 0.5f;
    fade_bg(&g_bg_light, 0, 0.1f);
}

#include "ego_init.h"

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} ObjC30_09126_1c38;

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    EgoNdPart part120;  /* 0x120 */
    EgoVec pos220;      /* 0x220 */
    EgoVec pos250;      /* 0x250 */
    EgoVec scl280;      /* 0x280 */
    EgoVec scl2B0;      /* 0x2B0 */
    EgoStdMat mat2E0;   /* 0x2E0 */
    EgoStdMat mat430;   /* 0x430 */
    float f580;         /* 0x580 */
    u16 state;          /* 0x584 */
} Work9126_09126_1c38;

extern struct Oef2Hdr *g_effect_oef2;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_target_ang;
extern EgoStdMat g_target_mat;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;
extern ObjC30_09126_1c38 g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void fira_single_task(EgoTaskCall *);
extern void fira_multi_task(EgoTaskCall *);
extern int ego_chr_is_flying(u32);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_bg(ObjC30_09126_1c38 *obj, EgoNode *parent) {
    struct { ObjC30_09126_1c38 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    EgoBgVal_init(&m);
}
static __inline__ void fade_bg(ObjC30_09126_1c38 *obj, int mode, float rate) {
    struct { ObjC30_09126_1c38 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void fira_start(Work9126_09126_1c38 *w)
{
    ObjC30_09126_1c38 *o = &g_bg_light;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_task_init(&w->task, fira_single_task, w);
        ego_task_push_back(&g_task_tag, &w->task);

        w->f580 = 0.0f;
        w->state = 0;

        ego_vec_init(&w->pos220, &g_scene_root);
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->pos220.v, 0);

        ego_vec_init(&w->scl280, &g_scene_root);
        w->scl280.v.x = 1.0f;
        w->scl280.v.y = 1.0f;
        w->scl280.v.z = 1.0f;
        w->scl280.v.w = 1.0f;
        ego_std_mat_init(&w->mat2E0, &g_scene_root, &g_root_mat, &w->pos220, &g_target_ang, &w->scl280);

        ego_part_init(&w->part20, &g_effect_root, &w->mat2E0, g_particle_cfg, &g_particle_heap_mgr, 2);
    } else {
        ego_task_init(&w->task, fira_multi_task, w);
        ego_task_push_back(&g_task_tag, &w->task);

        w->f580 = 0.0f;
        w->state = 0;

        ego_vec_init(&w->pos220, &g_scene_root);
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->pos220.v, 0);

        ego_vec_init(&w->scl280, &g_scene_root);
        w->scl280.v.x = 1.0f;
        w->scl280.v.y = 1.0f;
        w->scl280.v.z = 1.0f;
        w->scl280.v.w = 1.0f;
        ego_std_mat_init(&w->mat2E0, &g_scene_root, &g_root_mat, &w->pos220, &g_target_ang, &w->scl280);

        ego_part_init(&w->part20, &g_effect_root, &w->mat2E0, g_particle_cfg, &g_particle_heap_mgr, 1);
    }

    ego_se_init(&g_scene_ses[0], &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    init_bg(o, &g_effect_root);

    o->f6C = 0.5f;
    o->f68 = 0.5f;
    o->f64 = 0.5f;
    o->f60 = 0.5f;
    o->f38 = 0.5f;
    o->f34 = 0.5f;
    o->f30 = 0.5f;

    fade_bg(o, 0, 0.1f);
}

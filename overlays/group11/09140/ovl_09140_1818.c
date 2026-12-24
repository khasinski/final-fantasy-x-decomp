#include "ego_init.h"

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int unk2d0;         /* 0x2D0 */
    short unk2d4;       /* 0x2D4 */
} Arg09140;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3c[0x24];
    float f60;
    float f64;
    float f68;
    float f6c;
} Obj09140;

extern void ego_multi_hit_strike_damage_fade_task_095s(EgoTaskCall *);
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_target_ang;
extern EgoStdMat g_root_mat;
extern EgoVec g_root_pos;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;
extern Obj09140 g_bg_light;
extern u8 g_target_ids;
extern struct Oef2Hdr *g_effect_oef2;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern int ego_chr_is_flying(int);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_bg(Obj09140 *obj, EgoNode *parent) {
    struct { Obj09140 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    EgoBgVal_init(&m);
}
static __inline__ void fade_bg(Obj09140 *obj, int mode, float rate) {
    struct { Obj09140 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void waterga_start(Arg09140 *arg0)
{
    ego_task_init(&arg0->task, ego_multi_hit_strike_damage_fade_task_095s, arg0);
    ego_task_push_back(&g_task_tag, &arg0->task);

    arg0->unk2d0 = 0;
    arg0->unk2d4 = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&arg0->pos, &g_scene_root);
    ego_vec_init(&arg0->scl, &g_scene_root);
    arg0->scl.v.x = 1.0f;
    arg0->scl.v.y = 1.0f;
    arg0->scl.v.z = 1.0f;
    arg0->scl.v.w = 1.0f;
    ego_std_mat_init(&arg0->mat, &g_scene_root, &g_root_mat, &arg0->pos, &g_target_ang, &arg0->scl);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &arg0->pos.v, 0);
        ego_part_init(&arg0->part, &g_effect_root, &arg0->mat, g_particle_cfg, &g_particle_heap_mgr, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &arg0->pos.v, 1);
        arg0->pos.v.y -= 0.2f;
        ego_part_init(&arg0->part, &g_effect_root, &arg0->mat, g_particle_cfg, &g_particle_heap_mgr, 0);
    }

    ego_se_init(&g_scene_ses[0], &g_scene_root, &arg0->mat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &arg0->mat, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    init_bg(&g_bg_light, &g_effect_root);

    g_bg_light.f6c = 1.0f / 3.0f;
    g_bg_light.f68 = 1.0f / 3.0f;
    g_bg_light.f64 = 1.0f / 3.0f;
    g_bg_light.f60 = 1.0f / 3.0f;
    g_bg_light.f38 = 1.0f / 3.0f;
    g_bg_light.f34 = 1.0f / 3.0f;
    g_bg_light.f30 = 1.0f / 3.0f;

    fade_bg(&g_bg_light, 0, 0.1f);
}

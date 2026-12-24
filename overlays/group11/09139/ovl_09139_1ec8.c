/* Effect 09139 (Thundaga, underwater; also Lightning Marble and Thundaja): start function and task of the scene. The
 * first particle part and two sounds start at the first target and the map is dimmed to a third. At 1.35 seconds the
 * task starts a second part together with the damage, at 1.9 a third part 50 units above the target, and at 2 seconds
 * it brings the map light back. The version for dry land is 09138. */
#include "ego_init.h"

#include "ovl_resident.h"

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
} ObjF30;

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    EgoNdPart part120;  /* 0x120 */
    EgoNdPart part220;  /* 0x220 */
    EgoVec pos320;      /* 0x320 */
    EgoVec pos350;      /* 0x350 */
    EgoVec pos380;      /* 0x380 */
    EgoVec scl3B0;      /* 0x3B0 */
    EgoVec scl3E0;      /* 0x3E0 */
    EgoVec scl410;      /* 0x410 */
    EgoStdMat mat440;   /* 0x440 */
    EgoStdMat mat590;   /* 0x590 */
    EgoStdMat mat6E0;   /* 0x6E0 */
    float f830;         /* 0x830 */
    u16 state;          /* 0x834 */
} Work9139;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_target_ang;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;
extern ObjF30 g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);

static __inline__ void init_bg(ObjF30 *obj, EgoNode *parent) {
    struct { ObjF30 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    EgoBgVal_init(&m);
}
static __inline__ void fade_bg(ObjF30 *obj, int mode, float rate) {
    struct { ObjF30 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}
static __inline__ void fade_bg_thresh(ObjF30 *obj, int mode, float rate, float thresh) {
    struct { ObjF30 *obj; int mode; float rate; float thresh; } m;
    m.obj = obj; m.mode = mode; m.rate = rate; m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}

void thundaga_uw_task(EgoTaskCall *a0)
{
    Work9139 *w = (Work9139 *)a0->context;
    float t;

    t = w->f830 + (1.0f / 30.0f);
    w->f830 = t;
    switch (w->state) {
    case 0:
        if (t >= 1.35f) {
            ego_vec_init(&w->pos350, &g_scene_root);
            ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->pos350.v, 0);
            w->pos350.v.y += 10.0f;

            ego_vec_init(&w->scl3E0, &g_scene_root);
            w->scl3E0.v.x = 1.0f;
            w->scl3E0.v.y = 1.0f;
            w->scl3E0.v.z = 1.0f;
            w->scl3E0.v.w = 0.8f;
            ego_std_mat_init(&w->mat590, &g_scene_root, &g_root_mat, &w->pos350, &g_target_ang, &w->scl3E0);

            ego_part_init(&w->part120, &g_effect_root, &w->mat590, g_particle_cfg, &g_particle_heap_mgr, 0);

            MsSetDamage(g_caster_id, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            ego_vec_init(&w->pos320, &g_scene_root);
            ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->pos320.v, 0);
            w->pos320.v.y -= 50.0f;

            ego_vec_init(&w->scl410, &g_scene_root);
            w->scl410.v.x = 1.0f;
            w->scl410.v.y = 1.0f;
            w->scl410.v.z = 1.0f;
            w->scl410.v.w = 0.8f;
            ego_std_mat_init(&w->mat6E0, &g_scene_root, &g_root_mat, &w->pos320, &g_target_ang, &w->scl410);

            ego_part_init(&w->part220, &g_effect_root, &w->mat6E0, g_particle_cfg, &g_particle_heap_mgr, 2);

            w->state++;
        }
        break;
    case 2:
        if (t >= 2.0f) {
            g_bg_light.f6C = 1.0f;
            g_bg_light.f68 = 1.0f;
            g_bg_light.f64 = 1.0f;
            g_bg_light.f60 = 1.0f;
            g_bg_light.f38 = 1.0f;
            g_bg_light.f34 = 1.0f;
            g_bg_light.f30 = 1.0f;

            fade_bg_thresh(&g_bg_light, 0, 0.05f, 1.0f);
            ego_task_unlink(a0->task);
        }
        break;
    }
}

void thundaga_uw_start(Work9139 *w)
{
    ego_task_init(&w->task, thundaga_uw_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    w->f830 = 0.0f;
    w->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&w->pos380, &g_scene_root);
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->pos380.v, 0);

    ego_vec_init(&w->scl3B0, &g_scene_root);
    w->scl3B0.v.x = 1.0f;
    w->scl3B0.v.y = 1.0f;
    w->scl3B0.v.z = 1.0f;
    w->scl3B0.v.w = 0.8f;
    ego_std_mat_init(&w->mat440, &g_scene_root, &g_root_mat, &w->pos380, &g_target_ang, &w->scl3B0);

    ego_part_init(&w->part20, &g_effect_root, &w->mat440, g_particle_cfg, &g_particle_heap_mgr, 1);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &w->mat440, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &w->mat440, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    init_bg(&g_bg_light, &g_effect_root);

    g_bg_light.f6C = 1.0f / 3.0f;
    g_bg_light.f68 = 1.0f / 3.0f;
    g_bg_light.f64 = 1.0f / 3.0f;
    g_bg_light.f60 = 1.0f / 3.0f;
    g_bg_light.f38 = 1.0f / 3.0f;
    g_bg_light.f34 = 1.0f / 3.0f;
    g_bg_light.f30 = 1.0f / 3.0f;

    fade_bg(&g_bg_light, 0, 0.1f);
}

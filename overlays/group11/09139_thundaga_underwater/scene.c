/* Effect 09139 (Thundaga, underwater; also Lightning Marble and Thundaja): start function and task of the scene. The
 * first particle part and two sounds start at the first target and the map is dimmed to a third. At 1.35 seconds the
 * task starts a second part together with the damage, at 1.9 a third part 50 units above the target, and at 2 seconds
 * it brings the map light back. The version for dry land is 09138. */
#include "shared/ego/objects.h"

#include "shared/battle/resident_api.h"

/* Work of the scene: each of the three particle parts has a position, a scale and a matrix. */
typedef struct {
    EgoTask task;
    u8 pad18[8];
    EgoNdPart strikePart;       /* 0x020 */
    EgoNdPart hitPart;          /* 0x120 */
    EgoNdPart afterPart;        /* 0x220 */
    EgoVec afterPos;            /* 0x320 */
    EgoVec hitPos;              /* 0x350 */
    EgoVec strikePos;           /* 0x380 */
    EgoVec strikeScale;         /* 0x3B0 */
    EgoVec hitScale;            /* 0x3E0 */
    EgoVec afterScale;          /* 0x410 */
    EgoStdMat strikeMat;        /* 0x440 */
    EgoStdMat hitMat;           /* 0x590 */
    EgoStdMat afterMat;         /* 0x6E0 */
    float time;                 /* 0x830 seconds */
    u16 state;
} ThundagaWork;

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
extern ModelLight g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

void thundaga_uw_task(EgoTaskCall *call)
{
    ThundagaWork *w = (ThundagaWork *)call->context;
    float t;

    t = w->time + (1.0f / 30.0f);
    w->time = t;
    switch (w->state) {
    case 0:
        if (t >= 1.35f) {
            ego_vec_init(&w->hitPos, &g_scene_root);
            ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->hitPos.v, 0);
            w->hitPos.v.y += 10.0f;

            ego_vec_init(&w->hitScale, &g_scene_root);
            w->hitScale.v.x = 1.0f;
            w->hitScale.v.y = 1.0f;
            w->hitScale.v.z = 1.0f;
            w->hitScale.v.w = 0.8f;
            ego_std_mat_init(&w->hitMat, &g_scene_root, &g_root_mat, &w->hitPos, &g_target_ang, &w->hitScale);

            ego_part_init(&w->hitPart, &g_effect_root, &w->hitMat, g_particle_cfg, &g_particle_heap_mgr, 0);

            MsSetDamage(g_caster_id, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            ego_vec_init(&w->afterPos, &g_scene_root);
            ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->afterPos.v, 0);
            w->afterPos.v.y -= 50.0f;

            ego_vec_init(&w->afterScale, &g_scene_root);
            w->afterScale.v.x = 1.0f;
            w->afterScale.v.y = 1.0f;
            w->afterScale.v.z = 1.0f;
            w->afterScale.v.w = 0.8f;
            ego_std_mat_init(&w->afterMat, &g_scene_root, &g_root_mat, &w->afterPos, &g_target_ang, &w->afterScale);

            ego_part_init(&w->afterPart, &g_effect_root, &w->afterMat, g_particle_cfg, &g_particle_heap_mgr, 2);

            w->state++;
        }
        break;
    case 2:
        if (t >= 2.0f) {
            g_bg_light.factors[3] = 1.0f;
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;

            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);
            ego_task_unlink(call->task);
        }
        break;
    }
}

void thundaga_uw_start(ThundagaWork *w)
{
    ego_task_init(&w->task, thundaga_uw_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    w->time = 0.0f;
    w->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&w->strikePos, &g_scene_root);
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->strikePos.v, 0);

    ego_vec_init(&w->strikeScale, &g_scene_root);
    w->strikeScale.v.x = 1.0f;
    w->strikeScale.v.y = 1.0f;
    w->strikeScale.v.z = 1.0f;
    w->strikeScale.v.w = 0.8f;
    ego_std_mat_init(&w->strikeMat, &g_scene_root, &g_root_mat, &w->strikePos, &g_target_ang, &w->strikeScale);

    ego_part_init(&w->strikePart, &g_effect_root, &w->strikeMat, g_particle_cfg, &g_particle_heap_mgr, 1);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &w->strikeMat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &w->strikeMat, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    ego_bg_val_init(&g_bg_light, &g_effect_root);

    g_bg_light.factors[3] = 1.0f / 3.0f;
    g_bg_light.factors[2] = 1.0f / 3.0f;
    g_bg_light.factors[1] = 1.0f / 3.0f;
    g_bg_light.factors[0] = 1.0f / 3.0f;
    g_bg_light.color[2] = 1.0f / 3.0f;
    g_bg_light.color[1] = 1.0f / 3.0f;
    g_bg_light.color[0] = 1.0f / 3.0f;

    ego_bg_val_start_fade(&g_bg_light, 0, 0.1f);
}

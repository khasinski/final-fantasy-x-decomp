#include "shared/ego/objects.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"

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
    float f834;         /* 0x834 */
    u16 state;          /* 0x838 */
} Work9138_09138_1f18;

extern s32 g_caster_id;
extern int ego_chr_is_flying(s32);

void thundaga_task(EgoTaskCall *a0)
{
    Work9138_09138_1f18 *w = (Work9138_09138_1f18 *)a0->context;
    float t;

    t = w->f830 + (1.0f / 30.0f);
    w->f830 = t;
    switch (w->state) {
    case 0:
        if (t >= w->f834) {
            ego_vec_init(&w->pos350, &g_scene_root);

            sceVu0CopyVector(&w->pos350.v, &w->pos380.v);
            if (ego_chr_is_flying(g_target_ids) != 0) {
                w->pos350.v.y += 20.0f;
            } else {
                w->pos350.v.y += 4.0f;
            }

            ego_vec_init(&w->scl3E0, &g_scene_root);
            w->scl3E0.v.x = 1.0f;
            w->scl3E0.v.y = 1.0f;
            w->scl3E0.v.z = 1.0f;
            w->scl3E0.v.w = 0.8f * 0.36f;
            ego_std_mat_init(&w->mat590, &g_scene_root, &g_root_mat, &w->pos350, &g_target_ang, &w->scl3E0);

            ego_part_init(&w->part120, &g_effect_root, &w->mat590, g_particle_cfg, &g_particle_heap_mgr, 2);

            MsSetDamage(g_caster_id, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            ego_vec_init(&w->pos320, &g_scene_root);

            sceVu0CopyVector(&w->pos320.v, &w->pos380.v);
            w->pos320.v.y -= 50.0f;

            ego_vec_init(&w->scl410, &g_scene_root);
            w->scl410.v.x = 1.0f;
            w->scl410.v.y = 1.0f;
            w->scl410.v.z = 1.0f;
            w->scl410.v.w = 0.8f * 0.2f;
            ego_std_mat_init(&w->mat6E0, &g_scene_root, &g_root_mat, &w->pos320, &g_target_ang, &w->scl410);

            ego_part_init(&w->part220, &g_effect_root, &w->mat6E0, g_particle_cfg, &g_particle_heap_mgr, 1);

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
            ego_task_unlink(a0->task);
        }
        break;
    }
}

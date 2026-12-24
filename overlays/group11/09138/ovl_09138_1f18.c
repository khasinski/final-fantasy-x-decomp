#include "ego_init.h"

#include "ovl_resident.h"
#include "externs.h"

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
} ObjF80_09138_1f18;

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
extern ObjF80_09138_1f18 g_bg_light;
extern EgoPartRes *g_particle_cfg;

extern int ego_chr_is_flying(u32);
extern void EgoBgVal_start_fade_with_threshold(void *);

static __inline__ void fade_bg_thresh(ObjF80_09138_1f18 *obj, int mode, float rate, float thresh) {
    struct { ObjF80_09138_1f18 *obj; int mode; float rate; float thresh; } m;
    m.obj = obj; m.mode = mode; m.rate = rate; m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}

void thundaga_task(EgoTaskCall *a0)
{
    Work9138_09138_1f18 *w = (Work9138_09138_1f18 *)a0->context;
    float t;

    t = w->f830 + (1.0f / 30.0f);
    w->f830 = t;
    switch (w->state) {
    case 0:
        if (t >= w->f834) {
            ego_vec_init(&w->pos350, (EgoNode *)g_scene_root);

            sceVu0CopyVector(&w->pos350.v, &w->pos380.v);
            if (ego_chr_is_flying(g_target_ids) != 0) {
                w->pos350.v.y += 20.0f;
            } else {
                w->pos350.v.y += 4.0f;
            }

            ego_vec_init(&w->scl3E0, (EgoNode *)g_scene_root);
            w->scl3E0.v.x = 1.0f;
            w->scl3E0.v.y = 1.0f;
            w->scl3E0.v.z = 1.0f;
            w->scl3E0.v.w = 0.8f * 0.36f;
            ego_std_mat_init(&w->mat590, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &w->pos350, (EgoIVec *)g_target_ang, &w->scl3E0);

            ego_part_init(&w->part120, (EgoNode *)g_effect_root, &w->mat590, g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 2);

            MsSetDamage(g_caster_id, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            ego_vec_init(&w->pos320, (EgoNode *)g_scene_root);

            sceVu0CopyVector(&w->pos320.v, &w->pos380.v);
            w->pos320.v.y -= 50.0f;

            ego_vec_init(&w->scl410, (EgoNode *)g_scene_root);
            w->scl410.v.x = 1.0f;
            w->scl410.v.y = 1.0f;
            w->scl410.v.z = 1.0f;
            w->scl410.v.w = 0.8f * 0.2f;
            ego_std_mat_init(&w->mat6E0, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &w->pos320, (EgoIVec *)g_target_ang, &w->scl410);

            ego_part_init(&w->part220, (EgoNode *)g_effect_root, &w->mat6E0, g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 1);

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

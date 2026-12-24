#include "p6_overlay.h"
#include "p6_short_visit.h"
#include "ovl_resident.h"
#include "externs.h"
extern EgoTaskTag g_task_tag;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u32 g_precam_task_tag_flags;

extern void ego_sync_camera_and_pause(void);
extern void EgoStdMat_visit_thunk(void *);

int energy_ray_short_update(void)
{
    EgoShortVisit ctx;
    void *m[4];
    u32 idle;

    if (g_start_state < 4) {
        return 0;
    }

    func_002B37A0();
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    m[0] = &g_task_tag;
    EgoTaskTag_run_tasks(m);

    ctx.cur = &g_root_mat.node;
    ctx.mark = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&ctx);

    ctx.cur = &g_scene_root;
    ctx.mark = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    ctx.cur = &g_effect_root;
    ctx.mark = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    idle = g_task_tag.flags & 1;
    if (idle & g_precam_task_tag_flags) {
        if (g_effect_root.count == 0) {
            MsEffectTerminate(g_effect_id);
        }
    }
    return 0;
}

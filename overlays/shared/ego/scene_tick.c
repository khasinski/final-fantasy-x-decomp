#include "shared/ego/camera/camera_scene.h"
#include "common.h"
#include "shared/battle/resident_api.h"

#include "effect_scheduler.h"

extern int g_start_state;
extern u8 g_ego_visit_mark;
extern int g_effect_id;
extern u32 g_precam_task_tag_flags;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern void *g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoStdMat_visit_thunk(EgoIter *);
extern void EgoTaskTag_run_tasks(EgoTaskTag **);
extern void EgoCtrl_visit(EgoIter *);

int ego_effect_tick(void)
{
    EgoIter m0;
    EgoTaskTag *m1;
    u32 empty;

    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    m0.cur = &g_root_mat.transform.node;
    m0.mark = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&m0);

    m1 = &g_task_tag;
    EgoTaskTag_run_tasks(&m1);

    m0.cur = &g_scene_root;
    m0.mark = g_ego_visit_mark;
    EgoCtrl_visit(&m0);

    m0.cur = &g_effect_root;
    m0.mark = g_ego_visit_mark;
    EgoCtrl_visit(&m0);

    empty = g_task_tag.flags & 1;
    if (empty & g_precam_task_tag_flags) {
        if (g_effect_root.count == 0) {
            MsEffectTerminate(g_effect_id);
        }
    }

    return 0;
}

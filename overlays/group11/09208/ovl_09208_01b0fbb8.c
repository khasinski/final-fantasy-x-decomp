#include "p6_node.h"
#include "ovl_msg_types.h"

extern int g_start_state;
extern u8 g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;
extern u8 g_ego_visit_mark;
extern u8 g_root_mat[];
extern EgoTaskTag g_task_tag;
extern u8 g_scene_root[];
extern EgoNode g_effect_root;
extern u32 g_precam_task_tag_flags;
extern int g_effect_id;

extern void ego_sync_camera_and_pause(void);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);
extern void MsEffectTerminate(int);

int thors_hammer_update(void)
{
    CtxTick ctx;
    void *m[4];

    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    {
        u32 t = (u8)++g_ego_visit_mark;
        ctx.node = g_root_mat;
        ctx.tick = t;
        EgoStdMat_visit_thunk(&ctx);
    }

    m[0] = &g_task_tag;
    EgoTaskTag_run_tasks(m);

    ctx.node = g_scene_root;
    ctx.tick = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    ctx.node = &g_effect_root;
    ctx.tick = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    {
        u32 empty = g_task_tag.flags & 1;
        if (empty & g_precam_task_tag_flags) {
            if (g_effect_root.count == 0) {
                MsEffectTerminate(g_effect_id);
            }
        }
    }
    return 0;
}

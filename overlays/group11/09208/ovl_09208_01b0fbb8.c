#include "common.h"

#include "ovl_msg_types.h"
typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
    u32 pad10 : 31;
    u32 pad14;
    u16 f18;
} NodeTick_09208_01b0fbb8;

extern int g_start_state;
extern u8 g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;
extern u8 g_ego_visit_mark;
extern u8 g_root_mat[];
extern NodeTick_09208_01b0fbb8 g_task_tag;
extern u8 g_scene_root[];
extern NodeTick_09208_01b0fbb8 g_effect_root;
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

    if (g_task_tag.f10 & g_precam_task_tag_flags) {
        if (g_effect_root.f18 == 0) {
            MsEffectTerminate(g_effect_id);
        }
    }
    return 0;
}

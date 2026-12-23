#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
    u32 pad10 : 31;
    u32 pad14;
    u16 f18;
} NodeTick_09647_01b071e8;

extern NodeTick_09647_01b071e8 g_task_tag;
extern NodeTick_09647_01b071e8 g_effect_root;
extern u32 g_precam_task_tag_flags;

extern void ego_sync_camera_and_pause(void);
extern void EgoStdMat_visit_thunk(void *);

int energy_ray_short_update(void)
{
    CtxTick ctx;
    void *m[4];

    if (g_start_state < 4) {
        return 0;
    }

    func_002B37A0();
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    m[0] = &g_task_tag;
    EgoTaskTag_run_tasks(m);

    ctx.node = D_01B00830;
    ctx.tick = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&ctx);

    ctx.node = D_01B00A78;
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

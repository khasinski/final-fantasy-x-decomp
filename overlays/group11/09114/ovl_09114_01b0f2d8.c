#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_msg_types.h"
#include "ixion_scene.h"
#include "externs.h"

extern int g_start_state;
extern EgoNode g_effect_root;
extern u32 g_precam_task_tag_flags;
extern u32 g_before_wot_hook_id;
extern int g_effect_id;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);
extern void MsEffectTerminate(int);
void ixion_summon_update(void *arg0, void *arg1)
{
    CtxTick ctx;
    void *m[4];
    u32 empty;

    if (g_start_state < 4) {
        return;
    }

    g_PppCurrentHeapMgr = D_01B1EB50;
    ego_sync_camera_and_pause();

    ctx.node = &g_root_mat;
    ctx.tick = D_01B00964;
    EgoStdMat_visit_thunk(&ctx);

    m[0] = &g_task_tag;
    EgoTaskTag_run_tasks(m);

    ctx.node = &g_scene_root;
    ctx.tick = D_01B00964;
    EgoCtrl_visit(&ctx);

    ctx.node = &g_effect_root;
    ctx.tick = D_01B00964;
    EgoCtrl_visit(&ctx);

    empty = g_task_tag.flags & 1;
    if (empty & g_precam_task_tag_flags) {
        if (g_effect_root.count == 0) {
            op_func_before_wot_free(g_before_wot_hook_id);
            MsEffectTerminate(g_effect_id);
        }
    }
}

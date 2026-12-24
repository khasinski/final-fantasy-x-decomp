#include "ego_init.h"
#include "externs.h"

typedef struct {
    void *p0;
    u8 b4;
    u8 b5;
} MsgD198;

extern s32 g_start_state;
extern u8 g_particle_heap_mgr[];
extern s32 g_refract_cache_start;
extern s32 g_refract_cache_ptr;
extern s32 g_debris_particle_index;
extern u8 g_sym_0d30[];
extern EgoTaskTag g_task_tag;
extern u8 g_sym_0f70[];
extern EgoNode g_sym_0fb0;     /* root of the effects */
extern s32 g_precam_task_tag_flags;
extern int g_effect_id;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *msg);
extern void EgoCtrl_visit(void *msg);
extern void MsEffectTerminate(int);
s32 aerospark_uw_update(void)
{
    MsgD198 msg;
    void *p10;

    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    g_debris_particle_index = 0;
    g_refract_cache_ptr = g_refract_cache_start;

    msg.p0 = g_sym_0d30;
    msg.b5 = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&msg);

    p10 = &g_task_tag;
    EgoTaskTag_run_tasks(&p10);

    msg.p0 = g_sym_0f70;
    msg.b5 = g_ego_visit_mark;
    EgoCtrl_visit(&msg);

    msg.p0 = &g_sym_0fb0;
    msg.b5 = g_ego_visit_mark;
    EgoCtrl_visit(&msg);

    {
        s32 v = g_task_tag.flags & 1;
        if (v & g_precam_task_tag_flags) {
            if (g_sym_0fb0.count == 0) {
                MsEffectTerminate(g_effect_id);
            }
        }
    }
    return 0;
}

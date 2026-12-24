#include "common.h"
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
extern u8 g_task_tag[];
extern u8 g_sym_0f70[];
extern u8 g_sym_0fb0[];
extern s32 g_precam_task_tag_flags;
extern int g_effect_id;

extern void ego_sync_camera_and_pause(void);
extern void EgoStdMat_visit_thunk(void *msg);
extern void EgoTaskTag_run_tasks(void *msg);
extern void EgoCtrl_visit(void *msg);
extern void MsEffectTerminate(int);
s32 aerospark_uw_update(void)
{
    MsgD198 m0;
    void *p10;

    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    g_debris_particle_index = 0;
    g_refract_cache_ptr = g_refract_cache_start;

    m0.p0 = g_sym_0d30;
    m0.b5 = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&m0);

    p10 = g_task_tag;
    EgoTaskTag_run_tasks(&p10);

    m0.p0 = g_sym_0f70;
    m0.b5 = g_ego_visit_mark;
    EgoCtrl_visit(&m0);

    m0.p0 = g_sym_0fb0;
    m0.b5 = g_ego_visit_mark;
    EgoCtrl_visit(&m0);

    {
        s32 v = *(s32 *)(g_task_tag + 16) & 1;
        if (v & g_precam_task_tag_flags) {
            if (*(u16 *)(g_sym_0fb0 + 24) == 0) {
                MsEffectTerminate(g_effect_id);
            }
        }
    }
    return 0;
}

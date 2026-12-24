#include "common.h"
#include "ovl_resident.h"

typedef struct {
    void *p0;
    u8 f4;
    u8 tag;
    u8 pad6[0xA];
} Msg78F8;

typedef struct {
    void *p0;
    u8 pad4[0xC];
} Msg78F8B;

typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
} ObjA60;

typedef struct {
    u8 pad00[0x18];
    u16 count;
} ObjAB8;

extern int g_start_state;
extern int g_effect_id;
extern u8 g_root_mat[];
extern int g_precam_task_tag_flags;
extern ObjA60 g_task_tag;
extern u8 g_ego_visit_mark;
extern u8 g_scene_root[];
extern ObjAB8 g_effect_root;
extern void *g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(Msg78F8B *);
extern void EgoStdMat_visit_thunk(Msg78F8 *);
extern void EgoCtrl_visit(Msg78F8 *);

int ego_effect_tick_tasks_first(void)
{
    Msg78F8 m0;
    Msg78F8B m1;

    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    m1.p0 = &g_task_tag;
    EgoTaskTag_run_tasks(&m1);

    m0.p0 = g_root_mat;
    m0.tag = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&m0);

    m0.p0 = g_scene_root;
    m0.tag = g_ego_visit_mark;
    EgoCtrl_visit(&m0);

    m0.p0 = &g_effect_root;
    m0.tag = g_ego_visit_mark;
    EgoCtrl_visit(&m0);

    if (g_task_tag.f10 & g_precam_task_tag_flags) {
        if (g_effect_root.count == 0) {
            MsEffectTerminate(g_effect_id);
        }
    }

    return 0;
}

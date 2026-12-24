#include "common.h"
#include "ovl_resident.h"

typedef struct {
    void *p0;
    u8 f4;
    u8 tag;
    u8 pad6[0xA];
} MsgDB18;

typedef struct {
    void *p0;
    u8 pad4[0xC];
} MsgDB18B;

typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
} ObjCD8;

typedef struct {
    u8 pad00[0x18];
    u16 count;
} ObjD30;

extern int g_start_state;
extern u8 g_ego_visit_mark;
extern int g_effect_id;
extern u8 g_root_mat[];
extern int g_precam_task_tag_flags;
extern ObjCD8 g_task_tag;
extern u8 g_scene_root[];
extern ObjD30 g_effect_root;
extern void *g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoStdMat_visit_thunk(MsgDB18 *);
extern void EgoTaskTag_run_tasks(MsgDB18B *);
extern void EgoCtrl_visit(MsgDB18 *);

int ego_effect_tick(void)
{
    MsgDB18 m0;
    MsgDB18B m1;

    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    m0.p0 = g_root_mat;
    m0.tag = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&m0);

    m1.p0 = &g_task_tag;
    EgoTaskTag_run_tasks(&m1);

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

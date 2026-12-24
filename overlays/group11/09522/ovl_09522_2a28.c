/* Shared 09522-family frame tick (256 B, 11 containers). */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int g_start_state;
extern int g_ego_packet_ptr;
extern int g_packet_buf_start;
extern int g_effect_id;
extern u8 g_ego_visit_mark;
extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoCtrl_visit(void *);

int ego_effect_tick_hooked(void)
{
    struct {
        void *p00;
        u8 pad04;
        u8 b05;
        u8 pad06[2];
    } a00;
    void *a10;

    if (g_start_state < 4) {
        return 0;
    }
    func_002B37A0();
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    g_ego_packet_ptr = g_packet_buf_start;
    ego_sync_camera_and_pause();

    g_ego_visit_mark++;
    a10 = g_task_tag;
    EgoTaskTag_run_tasks(&a10);

    a00.p00 = g_root_mat;
    a00.b05 = g_ego_visit_mark;
    EgoStdMat_visit_thunk(&a00);

    a00.p00 = g_scene_root;
    a00.b05 = g_ego_visit_mark;
    EgoCtrl_visit(&a00);

    a00.p00 = g_effect_root;
    a00.b05 = g_ego_visit_mark;
    EgoCtrl_visit(&a00);

    if ((*(u32 *)(g_task_tag + 0x10) & 1) && *(u16 *)(g_effect_root + 0x18) == 0) {
        MsEffectTerminate(g_effect_id);
    }
    return 0;
}

/* Shared 09522-family frame tick (256 B, 11 containers). */
#include "shared/ego/objects.h"
#include "shared/battle/resident_api.h"

extern int g_start_state;
extern u8 *g_ego_packet_ptr;
extern u8 *g_packet_buf_start;
extern int g_effect_id;
extern u8 g_ego_visit_mark;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern struct HeapMgr *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

static __inline__ void ego_task_tag_run_tasks(EgoTaskTag *tag)
{
    EgoTaskTag *m = tag;
    EgoTaskTag_run_tasks(&m);
}

static __inline__ void ego_ctrl_visit(EgoNode *node, u8 mark)
{
    struct { EgoNode *node; u8 done, mark; } m;
    m.node = node;
    m.mark = mark;
    EgoCtrl_visit(&m);
}

int ego_effect_tick_hooked(void)
{
    if (g_start_state < 4) {
        return 0;
    }
    func_002B37A0();
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    g_ego_packet_ptr = g_packet_buf_start;
    ego_sync_camera_and_pause();

    g_ego_visit_mark++;
    ego_task_tag_run_tasks(&g_task_tag);
    ego_std_mat_visit(&g_root_mat, g_ego_visit_mark);
    ego_ctrl_visit(&g_scene_root, g_ego_visit_mark);
    ego_ctrl_visit(&g_effect_root, g_ego_visit_mark);

    if ((g_task_tag.flags & 1) && g_effect_root.count == 0) {
        MsEffectTerminate(g_effect_id);
    }
    return 0;
}

/* Effect 09470 (Vitality; also Mega and Hyper Vitality, Stamina Tablet and Stamina Tonic): runs the tasks and draw
 * nodes of the scene every frame and ends the effect when none is left. The scene itself is
 * shared/ego/group_burst.c: it dims the map and starts a particle with sound at one target after the other. The
 * other files here draw a second copy of a character's mesh (class EgoChrOvr) for an aura that nothing in this
 * overlay starts. */
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/short_visit.h"

#include "shared/battle/resident_api.h"

struct HeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(EgoTaskTag **);
extern void EgoCtrl_visit(EgoShortVisit *);

extern s32 g_start_state;
extern void *g_ego_packet_ptr;
extern void *g_packet_buf_start;
extern u32 g_effect_id;                      /* key of the effect */
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern u8 g_ego_visit_mark;                       /* mark of the current visit */
extern EgoNode g_scene_root;                  /* transforms */
extern EgoNode g_effect_root;                  /* what is drawn */
extern struct HeapMgr g_particle_heap_mgr;
extern struct HeapMgr *g_PppCurrentHeapMgr;

static __inline__ void ego_task_tag_run_tasks(EgoTaskTag *tag)
{
    EgoTaskTag *m = tag;
    EgoTaskTag_run_tasks(&m);
}

static __inline__ void ego_ctrl_visit(EgoNode *node, u8 mark)
{
    EgoShortVisit m;
    m.cur = node;
    m.mark = mark;
    EgoCtrl_visit(&m);
}

/* One frame of the effect; it ends when no task and no drawn object is left. */
s32 vitality_update(void)
{
    func_002B37A0();
    if (g_start_state < 4) {
        return 0;
    }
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

#include "p6_overlay.h"
#include "p6_short_visit.h"
#include "externs.h"

extern void *g_ego_packet_ptr;
extern u8 g_ego_visit_mark;
extern EgoTaskTag g_task_tag;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoCtrl_visit(void *);
extern void fn_sys_1cddd8(void *);

static __inline__ void call_cc08(EgoTaskTag *a) { void *pad[4]; EgoTaskTag *m = a; EgoTaskTag_run_tasks(&m); }
static __inline__ void call_96d8(void *a, u8 b5) { EgoShortVisit m; m.cur = a; m.mark = b5; EgoStdMat_visit_thunk(&m); }
static __inline__ void call_43c0(void *a, u8 b5) { EgoShortVisit m; m.cur = a; m.mark = b5; EgoCtrl_visit(&m); }

int elemental_shift_update(void) {
    if (g_start_state < 4) {
        return 0;
    }
    g_ego_packet_ptr = g_packet_buf_start;
    ego_sync_camera_and_pause();
    g_ego_visit_mark += 1;
    call_cc08(&g_task_tag);
    call_96d8(&g_root_mat, g_ego_visit_mark);
    call_43c0(&g_scene_root, g_ego_visit_mark);
    call_43c0(&g_effect_root, g_ego_visit_mark);
    if ((g_task_tag.flags & 1) != 0 && g_effect_root.count == 0) {
        fn_sys_1cddd8(g_effect_id);
    }
    return 0;
}

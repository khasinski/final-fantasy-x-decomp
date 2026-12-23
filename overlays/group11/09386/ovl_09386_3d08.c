typedef unsigned char u8;
typedef unsigned short u16;
#include "../../types/Msg1_09386.h"
#include "externs.h"
typedef struct { void *a; u8 b04; u8 b05; u8 pad[2]; } MsgStep;

extern void *g_ego_packet_ptr;
extern u8 g_ego_visit_mark;
extern u8 g_task_tag[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoCtrl_visit(void *);
extern void fn_sys_1cddd8(void *);

static __inline__ void call_cc08(void *a) { void *pad[4]; Msg1_09386 m; m.a = a; EgoTaskTag_run_tasks(&m); }
static __inline__ void call_96d8(void *a, u8 b5) { MsgStep m; m.a = a; m.b05 = b5; EgoStdMat_visit_thunk(&m); }
static __inline__ void call_43c0(void *a, u8 b5) { MsgStep m; m.a = a; m.b05 = b5; EgoCtrl_visit(&m); }

int elemental_shift_update(void) {
    if (g_start_state < 4) {
        return 0;
    }
    g_ego_packet_ptr = g_packet_buf_start;
    ego_sync_camera_and_pause();
    g_ego_visit_mark += 1;
    call_cc08(g_task_tag);
    call_96d8(g_root_mat, g_ego_visit_mark);
    call_43c0(g_scene_root, g_ego_visit_mark);
    call_43c0(g_effect_root, g_ego_visit_mark);
    if ((*(int *)(g_task_tag + 16) & 1) != 0 && *(u16 *)(g_effect_root + 24) == 0) {
        fn_sys_1cddd8(g_effect_id);
    }
    return 0;
}

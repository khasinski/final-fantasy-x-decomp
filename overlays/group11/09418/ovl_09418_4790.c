#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x140];
    u8 *p140;
    u8 *p144;
    u8 *p148;
} Node4790;

typedef struct {
    u8 pad00[0x50];
    Node4790 *p50;
    u8 pad54[0xAC];
} Entry4790;

typedef struct {
    u8 pad00[0x10];
    u32 flags;
} B40Struct;

extern int g_start_state;
extern u32 g_ego_packet_ptr;
extern u32 g_packet_buf_start;
extern u8 g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;
extern B40Struct g_task_tag;
extern u8 g_ego_visit_mark;
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u32 g_debug_edit_enabled;
extern int g_debug_edit_part_count;
extern int g_debug_edit_part_index;
extern Entry4790 *g_debug_edit_parts;
extern u8 g_debug_cursor_pos[];
extern u32 g_effect_id;

void ego_sync_camera_and_pause(void);
void EgoTaskTag_run_tasks(void *);
void EgoStdMat_visit_thunk(void *);
void EgoCtrl_visit(void *);
int effect_debug_pad_transform_ctrl(void *, void *, void *);
void debug_draw_axis_cross(void);
extern void MsEffectTerminate(int);
int geosgano_collapse_update(void)
{
    struct {
        void *a;
        u8 pad4;
        u8 b5;
        u8 pad6[0xA];
        void *p10;
    } arg;

    if (g_start_state >= 4) {
        g_PppCurrentHeapMgr = g_particle_heap_mgr;
        g_ego_packet_ptr = g_packet_buf_start;
        ego_sync_camera_and_pause();
        g_ego_visit_mark++;
        arg.p10 = &g_task_tag;
        EgoTaskTag_run_tasks(&arg.p10);
        arg.a = g_root_mat;
        arg.b5 = g_ego_visit_mark;
        EgoStdMat_visit_thunk(&arg);
        arg.a = g_scene_root;
        arg.b5 = g_ego_visit_mark;
        EgoCtrl_visit(&arg);
        if (g_debug_edit_enabled != 0) {
            Node4790 *n = g_debug_edit_parts[g_debug_edit_part_index].p50;
            int s2 = effect_debug_pad_transform_ctrl(n->p140 + 0x20, n->p148 + 0x20, n->p144 + 0x20);
            arg.a = g_debug_edit_parts[g_debug_edit_part_index].p50;
            arg.b5 = g_ego_visit_mark;
            EgoStdMat_visit_thunk(&arg);
            *(u_long128 *)g_debug_cursor_pos = *(u_long128 *)(g_debug_edit_parts[g_debug_edit_part_index].p50->p140 + 0x20);
            debug_draw_axis_cross();
            if (s2 & 2) {
                g_debug_edit_part_index++;
                if (g_debug_edit_part_index >= g_debug_edit_part_count) {
                    g_debug_edit_part_index = 0;
                }
            } else if (s2 & 1) {
                g_debug_edit_part_index--;
                if (g_debug_edit_part_index < 0) {
                    g_debug_edit_part_index = g_debug_edit_part_count - 1;
                }
            }
        }
        arg.a = g_effect_root;
        arg.b5 = g_ego_visit_mark;
        EgoCtrl_visit(&arg);
        if ((g_task_tag.flags & 1) == 0) {
            return 0;
        }
        if (*(u16 *)(g_effect_root + 0x18) != 0) {
            return 0;
        }
        MsEffectTerminate(g_effect_id);
    }
    return 0;
}

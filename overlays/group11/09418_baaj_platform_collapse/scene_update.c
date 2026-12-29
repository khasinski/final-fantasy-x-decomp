#include "shared/ego/effect_scheduler.h"
#include "vu0.h"

extern int g_start_state;
extern u32 g_ego_packet_ptr;
extern u32 g_packet_buf_start;
extern u8 g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;
extern EgoTaskTag g_task_tag;
extern u8 g_ego_visit_mark;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u32 g_debug_edit_enabled;
extern int g_debug_edit_part_count;
extern int g_debug_edit_part_index;
extern EgoNdPart *g_debug_edit_parts;
extern u8 g_debug_cursor_pos[];
extern u32 g_effect_id;

void ego_sync_camera_and_pause(void);
void EgoTaskTag_run_tasks(void *);
void EgoStdMat_visit_thunk(void *);
void EgoCtrl_visit(void *);
u16 effect_debug_pad_transform_ctrl(void *, void *, void *);
void debug_draw_axis_cross(void);
extern void MsEffectTerminate(int);
int geosgano_collapse_update(void)
{
    struct {
        EgoIter visit;
        EgoTaskTag *tag;
    } arg;

    if (g_start_state >= 4) {
        g_PppCurrentHeapMgr = g_particle_heap_mgr;
        g_ego_packet_ptr = g_packet_buf_start;
        ego_sync_camera_and_pause();
        g_ego_visit_mark++;
        arg.tag = &g_task_tag;
        EgoTaskTag_run_tasks(&arg.tag);
        arg.visit.cur = &g_root_mat.node;
        arg.visit.mark = g_ego_visit_mark;
        EgoStdMat_visit_thunk(&arg);
        arg.visit.cur = &g_scene_root;
        arg.visit.mark = g_ego_visit_mark;
        EgoCtrl_visit(&arg);
        if (g_debug_edit_enabled != 0) {
            EgoStdMat *mat = g_debug_edit_parts[g_debug_edit_part_index].transform;
            int pressed = effect_debug_pad_transform_ctrl(&mat->positionNode->v, &mat->rotationNode->v, &mat->scaleNode->v);
            arg.visit.cur = &g_debug_edit_parts[g_debug_edit_part_index].transform->node;
            arg.visit.mark = g_ego_visit_mark;
            EgoStdMat_visit_thunk(&arg);
            *(u_long128 *)g_debug_cursor_pos = *(u_long128 *)&g_debug_edit_parts[g_debug_edit_part_index].transform->positionNode->v;
            debug_draw_axis_cross();
            if (pressed & 2) {
                g_debug_edit_part_index++;
                if (g_debug_edit_part_index >= g_debug_edit_part_count) {
                    g_debug_edit_part_index = 0;
                }
            } else if (pressed & 1) {
                g_debug_edit_part_index--;
                if (g_debug_edit_part_index < 0) {
                    g_debug_edit_part_index = g_debug_edit_part_count - 1;
                }
            }
        }
        arg.visit.cur = &g_effect_root;
        arg.visit.mark = g_ego_visit_mark;
        EgoCtrl_visit(&arg);
        if ((g_task_tag.flags & 1) == 0) {
            return 0;
        }
        if (g_effect_root.count != 0) {
            return 0;
        }
        MsEffectTerminate(g_effect_id);
    }
    return 0;
}

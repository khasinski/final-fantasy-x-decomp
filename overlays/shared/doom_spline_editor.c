#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "doom_scene_state.h"
#include "shared/debug/debug_pad.h"

extern s32 g_debug_spline_point_index;
extern float g_debug_cursor_pos[4];
extern u8 g_debug_spline_packet_buf[];

void effect_debug_pad_transform_ctrl(float *pos, s32 *rot, float *scale);
void effect_debug_print_vec4_array(void *, s32);
void effect_debug_draw_axis_cross(void);

void effect_debug_spline_editor(float *table, u_long128 *points, s32 count) {
    float viewScreen[4][4] __attribute__((aligned(16)));
    u_long128 *point = &points[g_debug_spline_point_index];

    *(u_long128 *)g_debug_cursor_pos = *point;
    effect_debug_pad_transform_ctrl(g_debug_cursor_pos, 0, 0);
    if (g_debug_pad_held != 0) {
        u16 pad = g_debug_pad_trig;
        if (pad & OP_PAD_SELECT) {
            effect_debug_print_vec4_array(points, count);
        } else if (g_debug_move_mode < DEBUG_MOVE_LOCK) {
            if (pad & OP_PAD_R2) {
                g_debug_spline_point_index++;
                if (g_debug_spline_point_index >= count) {
                    g_debug_spline_point_index = 0;
                }
            copy_sel:
                point = &points[g_debug_spline_point_index];
                *(u_long128 *)g_debug_cursor_pos = *point;
            } else if (pad & OP_PAD_L2) {
                g_debug_spline_point_index--;
                if (g_debug_spline_point_index < 0) {
                    g_debug_spline_point_index = count - 1;
                }
                goto copy_sel; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        *point = *(u_long128 *)g_debug_cursor_pos;
        op_spline_xyz_table(table, (float *)points, count);
    }
    effect_debug_draw_axis_cross();
    sceVu0MulMatrix(viewScreen, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3(points, table, count, viewScreen, g_debug_spline_packet_buf);
}

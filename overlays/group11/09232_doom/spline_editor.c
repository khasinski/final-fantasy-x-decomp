#include "common.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "reaper_state.h"

extern s32 g_debug_spline_point_index;
extern P8Vec g_debug_cursor_pos;
extern u8 g_debug_spline_packet_buf[];

extern void effect_debug_pad_transform_ctrl(void *, void *, void *);
extern void effect_debug_draw_axis_cross(void);
extern void effect_debug_print_vec4_array(void *, int);

void effect_debug_spline_editor(float *table, P8Vec *pts, int count)
{
    float mtx[16];
    P8Vec *p;

    p = &pts[g_debug_spline_point_index];
    g_debug_cursor_pos.q = p->q;
    effect_debug_pad_transform_ctrl(&g_debug_cursor_pos, 0, 0);
    if (g_debug_pad_held != 0) {
        if (g_debug_pad_trig & 0x100) {
            effect_debug_print_vec4_array(pts, count);
        } else if (g_debug_move_mode < 2) {
            if (g_debug_pad_trig & 2) {
                g_debug_spline_point_index++;
                if (g_debug_spline_point_index >= count) {
                    g_debug_spline_point_index = 0;
                }
reload:
                p = &pts[g_debug_spline_point_index];
                g_debug_cursor_pos.q = p->q;
            } else if ((u16)(g_debug_pad_trig & 1)) {
                g_debug_spline_point_index--;
                if (g_debug_spline_point_index < 0) {
                    g_debug_spline_point_index = count - 1;
                }
                goto reload; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        p->q = g_debug_cursor_pos.q;
        op_spline_xyz_table(table, pts[0].f, count);
    }
    effect_debug_draw_axis_cross();
    sceVu0MulMatrix(mtx, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3(pts, table, count, mtx, g_debug_spline_packet_buf);
}

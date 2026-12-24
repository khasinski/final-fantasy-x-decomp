#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern s32 g_debug_spline_point_index;
extern float g_debug_cursor_pos[4];
extern u8 g_debug_spline_packet_buf[];

void effect_debug_pad_transform_ctrl(void *, s32, s32);
void effect_debug_print_vec4_array(void *, s32);
void effect_debug_draw_axis_cross(void);

void effect_debug_spline_editor(float *s5, u_long128 *s3, s32 s2) {
    float mat[4][4] __attribute__((aligned(16)));
    u_long128 *s1 = &s3[g_debug_spline_point_index];

    *(u_long128 *)g_debug_cursor_pos = *s1;
    effect_debug_pad_transform_ctrl(g_debug_cursor_pos, 0, 0);
    if (g_debug_pad_held != 0) {
        u16 pad = g_debug_pad_trig;
        if (pad & 0x100) {
            effect_debug_print_vec4_array(s3, s2);
        } else if (g_debug_move_mode < 2) {
            if (pad & 2) {
                g_debug_spline_point_index++;
                if (g_debug_spline_point_index >= s2) {
                    g_debug_spline_point_index = 0;
                }
            copy_sel:
                s1 = &s3[g_debug_spline_point_index];
                *(u_long128 *)g_debug_cursor_pos = *s1;
            } else if (pad & 1) {
                g_debug_spline_point_index--;
                if (g_debug_spline_point_index < 0) {
                    g_debug_spline_point_index = s2 - 1;
                }
                goto copy_sel; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        *s1 = *(u_long128 *)g_debug_cursor_pos;
        op_spline_xyz_table(s5, (float *)s3, s2);
    }
    effect_debug_draw_axis_cross();
    sceVu0MulMatrix(mat, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3(s3, s5, s2, mat, g_debug_spline_packet_buf);
}

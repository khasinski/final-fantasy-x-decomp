/* Debug spline point editor for 09142 (0x01B042B0..0x01B04480) and 09395 (0x01B055B8..0x01B05788). */
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct Vec4_09142_01b042b0 {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4_09142_01b042b0;

extern s32 g_debug_spline_point_index;
extern u_long128 g_debug_cursor_pos;
extern char g_msg_curpos[];
extern u8 g_debug_spline_packet_buf[];

extern void effect_debug_pad_transform_ctrl(void *, void *, void *);
extern void effect_debug_draw_axis_cross(void);
extern void effect_debug_print_vec4_array(void *, int);

void effect_debug_spline_editor(float *a0, Vec4_09142_01b042b0 *pts, int count)
{
    float mtx[16];
    Vec4_09142_01b042b0 *p;

    p = &pts[g_debug_spline_point_index];
    g_debug_cursor_pos = *(u_long128 *)p;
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
                g_debug_cursor_pos = *(u_long128 *)p;
            } else if ((u16)(g_debug_pad_trig & 1)) {
                g_debug_spline_point_index--;
                if (g_debug_spline_point_index < 0) {
                    g_debug_spline_point_index = count - 1;
                }
                goto reload; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        *(u_long128 *)p = g_debug_cursor_pos;
        printf(g_msg_curpos, (double)p->x, (double)p->y, (double)p->z);
        op_spline_xyz_table(a0, &pts[0].x, count);
    }
    effect_debug_draw_axis_cross();
    sceVu0MulMatrix(mtx, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3((u8 *)pts, a0, count, mtx, g_debug_spline_packet_buf);
}

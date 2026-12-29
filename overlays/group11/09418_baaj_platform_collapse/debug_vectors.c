#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/clip_vert.h"

typedef unsigned long u64;

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern u16 g_debug_pad_held;
extern u16 g_debug_pad_trig;
extern u8 g_debug_move_mode;
extern int g_debug_spline_point_index;
extern char g_msg_vec4_entry[];
extern char g_msg_spline_point[];
extern u8 g_debug_spline_packet_buf[];
extern u_long128 g_debug_cursor_pos;

extern void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor);
extern int printf(const char *, ...);
extern u16 effect_debug_pad_transform_ctrl(void *, int, int);
extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);
extern void effect_debug_emit_line_xy(u32, u32, u32, u32, u64);
extern void vu0_ftoi4_xy(s32 *, float *);

#include "shared/debug/debug_subdivided_line_draw.inc.c"

#include "shared/debug/debug_cursor_axes_draw.inc.c"

void debug_print_vec4_array(float (*m)[4], int n)
{
    int i;

    for (i = 0; i < n; i++, m++) {
        printf(g_msg_vec4_entry, (*m)[0], (*m)[1], (*m)[2], (*m)[3], i);
    }
}

#define SPLINE_INIT_LINE debug_spline_init_linear
#include "shared/math/spline_line.inc.c"
#undef SPLINE_INIT_LINE

#define SHARED_SPLINE_POINT_INDEX g_debug_spline_point_index
#define SHARED_POINT_MESSAGE g_msg_spline_point
#define SHARED_SPLINE_PACKET g_debug_spline_packet_buf
#include "shared/debug/debug_edit_spline_points.inc.c"
#undef SHARED_SPLINE_POINT_INDEX
#undef SHARED_POINT_MESSAGE
#undef SHARED_SPLINE_PACKET

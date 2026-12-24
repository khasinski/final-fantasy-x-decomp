#include "common.h"

#include "ovl_resident.h"
#include "clip_vert.h"
#include "debris.h"
typedef unsigned long u64;

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern u16 g_debug_pad_held;
extern u16 g_debug_pad_trig;
extern u8 g_debug_move_mode;
extern int g_debug_spline_point;
extern char g_msg_vec4_entry[];
extern char g_msg_debug_spline_point[];
extern char g_debug_spline_color[];
extern u_long128 g_debug_cursor_pos;

extern void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor);
extern int printf(const char *, ...);
extern void effect_debug_pad_transform_ctrl(void *, int, int);
extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);
extern void effect_debug_emit_line_xy(u32, u32, u32, u32, u64);
extern void vu0_ftoi4_xy(s32 *, float *);

#define SHARED_FN debug_draw_subdivided_line
#define SHARED_S1 effect_debug_line_pkt_alloc
#define SHARED_S2 vu0_ftoi4_xy
#define SHARED_S3 effect_debug_emit_line_xy
#define SHARED_S4 effect_debug_line_pkt_free
#include "shared/func_01B03680_09418.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN debug_draw_axis_cross
#define SHARED_S1 g_debug_cursor_pos
#define SHARED_S2 debug_draw_subdivided_line
#include "shared/func_01B03830_09418.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void debug_print_vec4_array(float (*m)[4], int n)
{
    int i;

    for (i = 0; i < n; i++, m++) {
        printf(g_msg_vec4_entry, (*m)[0], (*m)[1], (*m)[2], (*m)[3], i);
    }
}

void debug_spline_init_linear(float *table, float (*pts)[4], int n,
                   float x0, float y0, float z0,
                   float x1, float y1, float z1)
{
    int i;
    float (*p)[4] = pts;

    for (i = 0; i < n; i++, p++) {
        float t = (float)i / (float)(n - 1);
        (*p)[0] = x0 + (x1 - x0) * t;
        (*p)[1] = y0 + (y1 - y0) * t;
        (*p)[2] = z0 + (z1 - z0) * t;
        (*p)[3] = 1.0f;
    }
    op_spline_xyz_table(table, pts[0], n);
}

#define SHARED_FN debug_spline_editor_update
#define SHARED_S1 g_debug_spline_point
#define SHARED_S2 g_debug_cursor_pos
#define SHARED_S3 effect_debug_pad_transform_ctrl
#define SHARED_S4 g_debug_pad_held
#define SHARED_S5 g_debug_pad_trig
#define SHARED_S6 debug_print_vec4_array
#define SHARED_S7 g_debug_move_mode
#define SHARED_S8 g_msg_debug_spline_point
#define SHARED_S9 debug_draw_axis_cross
#define SHARED_S10 g_debug_spline_color
#include "shared/func_01B03AA0_09418.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10

void salvage_sin_debris_clear(void)
{
    int i;

    for (i = 127; i >= 0; i--) {
        g_debris_particles[i].life = 0;
    }
}

SalvageDebris *salvage_sin_particle_alloc(void)
{
    SalvageDebris *p = g_debris_particles;
    int i;

    for (i = 127; i != -1; i--, p++) {
        if (p->life == 0) {
            return p;
        }
    }
    return 0;
}

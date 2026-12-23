#include "common.h"

#include "ovl_resident.h"
#include "clip_vert.h"
typedef unsigned long u64;

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern u16 D_01B00050;
extern u16 D_01B00054;
extern u8 D_01B00056;
extern int D_01B0005C;
extern char D_01B0E468[];
extern char D_01B0E490[];
extern char D_01B0E4B0[];
extern u_long128 D_01B0F4C0;

extern void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor);
extern int func_002EF240(const char *, ...);
extern int effect_debug_pad_transform_ctrl(void *, int, int);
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
#define SHARED_S1 D_01B0F4C0
#define SHARED_S2 debug_draw_subdivided_line
#include "shared/func_01B03830_09418.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void debug_print_vec4_array(float (*m)[4], int n)
{
    int i;

    for (i = 0; i < n; i++, m++) {
        func_002EF240(D_01B0E468, (*m)[0], (*m)[1], (*m)[2], (*m)[3], i);
    }
}

void debug_spline_init_linear(float *a0, float (*pts)[4], int n,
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
    op_spline_xyz_table(a0, pts[0], n);
}

#define SHARED_FN debug_spline_editor_update
#define SHARED_S1 D_01B0005C
#define SHARED_S2 D_01B0F4C0
#define SHARED_S3 effect_debug_pad_transform_ctrl
#define SHARED_S4 D_01B00050
#define SHARED_S5 D_01B00054
#define SHARED_S6 debug_print_vec4_array
#define SHARED_S7 D_01B00056
#define SHARED_S8 D_01B0E490
#define SHARED_S9 debug_draw_axis_cross
#define SHARED_S10 D_01B0E4B0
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

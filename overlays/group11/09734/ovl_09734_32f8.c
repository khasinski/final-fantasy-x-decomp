#include "common.h"

#include "ovl_resident.h"
#include "clip_vert.h"
typedef unsigned long u64;

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern float g_debug_cursor_pos[3];

extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);
extern void effect_debug_emit_line_xyz(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba);
extern void vu0_ftoi4_xy(s32 *dst, float *src);
extern void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor);

void effect_debug_draw_line_3d(void *mtx, float *p0, float *p1, u64 rgba)
{
    float cur[4];
    float step[4];
    float proj[4];
    ClipVert vcur;
    ClipVert vprev;
    int i;

    step[0] = (p1[0] - p0[0]) * 0.125f;
    step[1] = (p1[1] - p0[1]) * 0.125f;
    step[2] = (p1[2] - p0[2]) * 0.125f;
    cur[0] = p0[0];
    cur[1] = p0[1];
    cur[2] = p0[2];
    cur[3] = 1.0f;
    effect_debug_line_pkt_alloc();
    i = 9;
    do {
        float w;
        float z;
        sceVu0ApplyMatrix(proj, mtx, cur);
        w = proj[3];
        z = 0.0f;
        if (w > z) {
            sceVu0DivVectorXYZ(proj, proj, w);
            if (sceVu0ClipScreen(proj) == 0) {
                vu0_ftoi4_xy(&vcur.x, proj);
                vcur.f10 = proj[3];
                vcur.clipped = 0;
            } else {
                vcur.clipped = 1;
            }
        } else {
            vcur.clipped = 1;
        }
        if (i != 9 && vcur.clipped == 0 && vprev.clipped == 0) {
            effect_debug_emit_line_xyz(vprev.x, vprev.y, vprev.z, vcur.x, vcur.y, vcur.z, rgba);
        }
        i--;
        vprev = vcur;
        cur[0] += step[0];
        cur[1] += step[1];
        cur[2] += step[2];
    } while (i != 0);
    effect_debug_line_pkt_free();
}

#define SHARED_FN effect_debug_draw_axis_cross
#define SHARED_S1 g_debug_cursor_pos
#define SHARED_S2 effect_debug_draw_line_3d
#include "shared/func_01B04028_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

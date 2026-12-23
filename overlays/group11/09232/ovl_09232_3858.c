#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct Vec4_09232_3858 {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4_09232_3858;

extern s32 D_01B00BFC;
extern u_long128 D_01B00C00;
extern u8 D_01B03C10[];

extern void effect_debug_pad_transform_ctrl(void *, void *, void *);
extern void effect_debug_draw_axis_cross(void);
extern void func_01B03788(void *, int);
extern void op_spline_draw_path3(void *, void *, int, void *, void *);

void effect_debug_spline_editor(float *a0, Vec4_09232_3858 *pts, int count)
{
    float mtx[16];
    Vec4_09232_3858 *p;

    p = &pts[D_01B00BFC];
    D_01B00C00 = *(u_long128 *)p;
    effect_debug_pad_transform_ctrl(&D_01B00C00, 0, 0);
    if (D_01B00BF0 != 0) {
        if (D_01B00BF4 & 0x100) {
            func_01B03788(pts, count);
        } else if (D_01B00BF6 < 2) {
            if (D_01B00BF4 & 2) {
                D_01B00BFC++;
                if (D_01B00BFC >= count) {
                    D_01B00BFC = 0;
                }
reload:
                p = &pts[D_01B00BFC];
                D_01B00C00 = *(u_long128 *)p;
            } else if ((u16)(D_01B00BF4 & 1)) {
                D_01B00BFC--;
                if (D_01B00BFC < 0) {
                    D_01B00BFC = count - 1;
                }
                goto reload; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        *(u_long128 *)p = D_01B00C00;
        op_spline_xyz_table(a0, &pts[0].x, count);
    }
    effect_debug_draw_axis_cross();
    sceVu0MulMatrix(mtx, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3(pts, a0, count, mtx, D_01B03C10);
}

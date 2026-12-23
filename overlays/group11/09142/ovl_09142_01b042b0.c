/* Debug spline point editor for 09142 (0x01B042B0..0x01B04480) and 09395 (0x01B055B8..0x01B05788). */
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct Vec4_09142_01b042b0 {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4_09142_01b042b0;

extern s32 D_01B00F1C;
extern u_long128 D_01B00F20;
extern char D_01B047D0[];
extern u8 D_01B047F0[];

extern void effect_debug_pad_transform_ctrl(void *, void *, void *);
extern void effect_debug_draw_axis_cross(void);
extern void effect_debug_print_vec4_array(void *, int);
extern void op_spline_draw_path3(u8 *spl, void *a, int n, void *mtx, u8 *pkt);

void effect_debug_spline_editor(float *a0, Vec4_09142_01b042b0 *pts, int count)
{
    float mtx[16];
    Vec4_09142_01b042b0 *p;

    p = &pts[D_01B00F1C];
    D_01B00F20 = *(u_long128 *)p;
    effect_debug_pad_transform_ctrl(&D_01B00F20, 0, 0);
    if (D_01B00F10 != 0) {
        if (D_01B00F14 & 0x100) {
            effect_debug_print_vec4_array(pts, count);
        } else if (D_01B00F16 < 2) {
            if (D_01B00F14 & 2) {
                D_01B00F1C++;
                if (D_01B00F1C >= count) {
                    D_01B00F1C = 0;
                }
reload:
                p = &pts[D_01B00F1C];
                D_01B00F20 = *(u_long128 *)p;
            } else if ((u16)(D_01B00F14 & 1)) {
                D_01B00F1C--;
                if (D_01B00F1C < 0) {
                    D_01B00F1C = count - 1;
                }
                goto reload; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        *(u_long128 *)p = D_01B00F20;
        func_002EF240(D_01B047D0, (double)p->x, (double)p->y, (double)p->z);
        op_spline_xyz_table(a0, &pts[0].x, count);
    }
    effect_debug_draw_axis_cross();
    sceVu0MulMatrix(mtx, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3((u8 *)pts, a0, count, mtx, D_01B047F0);
}

#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern s32 D_01B00BEC;
extern float D_01B00BF0[4];
extern u8 D_01B03A00[];

void effect_debug_pad_transform_ctrl(void *, s32, s32);
void fn_01b035d8(void *, s32);
void effect_debug_draw_axis_cross(void);
void op_spline_draw_path3(void *, void *, s32, void *, void *);

void effect_debug_spline_editor(float *s5, u_long128 *s3, s32 s2) {
    float mat[4][4] __attribute__((aligned(16)));
    u_long128 *s1 = &s3[D_01B00BEC];

    *(u_long128 *)D_01B00BF0 = *s1;
    effect_debug_pad_transform_ctrl(D_01B00BF0, 0, 0);
    if (D_01B00BE0 != 0) {
        u16 pad = D_01B00BE4;
        if (pad & 0x100) {
            fn_01b035d8(s3, s2);
        } else if (D_01B00BE6 < 2) {
            if (pad & 2) {
                D_01B00BEC++;
                if (D_01B00BEC >= s2) {
                    D_01B00BEC = 0;
                }
            copy_sel:
                s1 = &s3[D_01B00BEC];
                *(u_long128 *)D_01B00BF0 = *s1;
            } else if (pad & 1) {
                D_01B00BEC--;
                if (D_01B00BEC < 0) {
                    D_01B00BEC = s2 - 1;
                }
                goto copy_sel; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        *s1 = *(u_long128 *)D_01B00BF0;
        op_spline_xyz_table(s5, (float *)s3, s2);
    }
    effect_debug_draw_axis_cross();
    sceVu0MulMatrix(mat, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3(s3, s5, s2, mat, D_01B03A00);
}

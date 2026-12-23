#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 *D_01B07154;

extern void effect_target_get_root_mtx(int, float *);
extern void effect_target_get_root_light_mtx(int, float *);
extern void effect_get_light_color_mtx(float *);
extern int effect_target_get_handle(int);
extern void effect_gs_set_overlay_blend_state(void);
extern void mesh_draw_animated_uv(int, void *, float *, float *, unsigned long, float, int, float);
extern void effect_gs_restore_test_zbuf(void);

void blender_draw_uv_overlay(void)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    int alpha;
    int tmp;
    unsigned long *p;

    switch (D_01B07168) {
    case 0:
        {
            int n = 32;
            D_01B0716C--;
            alpha = ((n - D_01B0716C) * 128) / n;
            if (D_01B0716C == 0) {
                /* DEBT(FAKE): Clobber $16 so the timer reload uses the retail register allocation. */
                __asm__("" : : : "$16");
                D_01B0716C = n;
                D_01B07168++;
            }
        }
        break;
    case 1:
        alpha = 128;
        D_01B0716C--;
        if (D_01B0716C == 0) {
            D_01B0716C = 32;
            D_01B07168++;
        }
        break;
    case 2:
        {
            int n = 32;
            D_01B0716C--;
            alpha = (D_01B0716C * 128) / n;
            if (D_01B0716C == 0) {
                D_01B07168++;
            }
        }
        break;
    default:
        return;
    }

    sceVu0UnitMatrix(m3);
    effect_target_get_root_mtx(-1, m0);
    effect_target_get_root_light_mtx(-1, m1);
    effect_get_light_color_mtx(m2);
    tmp = effect_target_get_handle(-1);
    effect_gs_set_overlay_blend_state();

    D_01B07158 += 0.02f;
    if (D_01B07158 > 1.0f) {
        D_01B07158 -= 1.0f;
    }

    p = op_oef2_a_get(&D_01B0CBD0, 2, 3);
    mesh_draw_animated_uv(tmp, D_01B07154, m0, m3, *p, 0.0f, alpha, D_01B07158);
    effect_gs_restore_test_zbuf();
}

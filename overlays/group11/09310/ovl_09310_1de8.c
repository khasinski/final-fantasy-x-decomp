#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ffx/oef2.h"
extern u8 *g_caster_mdc;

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

    switch (g_uv_overlay_stage) {
    case 0:
        {
            int n = 32;
            g_uv_overlay_stage_frames_left--;
            alpha = ((n - g_uv_overlay_stage_frames_left) * 128) / n;
            if (g_uv_overlay_stage_frames_left == 0) {
                /* DEBT(FAKE): Clobber $16 so the timer reload uses the retail register allocation. */
                __asm__("" : : : "$16");
                g_uv_overlay_stage_frames_left = n;
                g_uv_overlay_stage++;
            }
        }
        break;
    case 1:
        alpha = 128;
        g_uv_overlay_stage_frames_left--;
        if (g_uv_overlay_stage_frames_left == 0) {
            g_uv_overlay_stage_frames_left = 32;
            g_uv_overlay_stage++;
        }
        break;
    case 2:
        {
            int n = 32;
            g_uv_overlay_stage_frames_left--;
            alpha = (g_uv_overlay_stage_frames_left * 128) / n;
            if (g_uv_overlay_stage_frames_left == 0) {
                g_uv_overlay_stage++;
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

    g_uv_overlay_scroll += 0.02f;
    if (g_uv_overlay_scroll > 1.0f) {
        g_uv_overlay_scroll -= 1.0f;
    }

    p = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 3);
    mesh_draw_animated_uv(tmp, g_caster_mdc, m0, m3, *p, 0.0f, alpha, g_uv_overlay_scroll);
    effect_gs_restore_test_zbuf();
}

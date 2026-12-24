#include "common.h"
#include "oef_texture.h"
#include "ovl_resident.h"

typedef unsigned long u64;

typedef struct {
    char pad00[0x5B4];
    float f5B4;
    s32 i5B8;
    s32 i5BC;
    s32 i5C0;
    s32 i5C4;
} Work1920;

extern Work1920 *g_scene_work;
extern u8 *g_caster_mdc;
extern Oef2Hdr g_effect_oef2_data;
extern void effect_gs_set_overlay_blend_state(void);
extern s32 effect_target_get_handle(s32);
extern void effect_target_get_root_mtx(s32, float *);
extern void mesh_draw_animated_uv(s32, void *, float *, float *, u64, s32, float, float);
extern void effect_gs_restore_test_zbuf(void);
extern void effect_task_free(void *);

void boss_hsv_death_uv_shell_task(void *a0)
{
    float m0[16];
    float m1[16];
    Work1920 *w = g_scene_work;
    s32 alpha;
    s32 id;
    u64 tex;
    float f;

    if (w->i5B8 > 0) {
        w->i5B8--;
        alpha = ((w->i5BC - w->i5B8) * 80) / w->i5BC;
    } else {
        w->i5C0--;
        alpha = (w->i5C0 * 80) / w->i5C4;
    }

    f = w->f5B4 + 0.01f;
    w->f5B4 = f;
    if (f > 1.0f) {
        w->f5B4 = f - 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    id = effect_target_get_handle(-1);
    tex = oef2Texture(&g_effect_oef2_data, 7)->header.tex0;
    sceVu0UnitMatrix(m1);
    effect_target_get_root_mtx(-1, m0);
    mesh_draw_animated_uv(id, g_caster_mdc, m0, m1, tex, alpha, 0.0f, w->f5B4);
    effect_gs_restore_test_zbuf();

    if (w->i5C0 <= 0) {
        effect_task_free(a0);
    }
}

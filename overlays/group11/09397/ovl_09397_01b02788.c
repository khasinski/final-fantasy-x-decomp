#include "common.h"
#include "oef_texture.h"

#include "ovl_resident.h"
typedef unsigned long u64;

typedef struct {
    char pad00[0x1448];
    float f1448;
    s32 i144C;
    s32 i1450;
    s32 i1454;
    s32 i1458;
} Work2788;

extern Work2788 *g_scene_work;
extern u8 *g_caster_mdc;
extern Oef2Hdr g_effect_oef2_data;
extern void effect_gs_set_overlay_blend_state(void);
extern s32 effect_target_get_handle(s32);
extern void effect_target_get_root_mtx(s32, float *);
extern void mesh_draw_animated_uv(s32, void *, float *, float *, u64, float, float, s32);
extern void effect_gs_restore_test_zbuf(void);
extern void effect_task_free(void *);

void dissolve_death_uv_shell_task(void *a0)
{
    float m0[16];
    float m1[16];
    Work2788 *w = g_scene_work;
    s32 alpha;
    s32 id;
    u64 tex;
    float f;

    if (w->i144C > 0) {
        w->i144C--;
        alpha = ((w->i1450 - w->i144C) * 80) / w->i1450;
    } else {
        w->i1454--;
        alpha = (w->i1454 * 80) / w->i1458;
    }

    f = w->f1448 - 0.015f;
    w->f1448 = f;
    if (f < 0.0f) {
        w->f1448 = f + 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    id = effect_target_get_handle(-1);
    tex = oef2Texture(&g_effect_oef2_data, 12)->header.tex0;
    sceVu0UnitMatrix(m1);
    sceVu0RotMatrixY(m1, m1, 1.5707964f);
    effect_target_get_root_mtx(-1, m0);
    mesh_draw_animated_uv(id, g_caster_mdc, m0, m1, tex, w->f1448, 0.0f, alpha);
    effect_gs_restore_test_zbuf();

    if (w->i1454 <= 0) {
        effect_task_free(a0);
    }
}

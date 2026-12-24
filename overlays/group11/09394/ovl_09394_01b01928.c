#include "scene.h"
#include "oef_texture.h"
#include "ovl_resident.h"
#include "externs.h"

typedef unsigned long u64;

extern Metamorphosis2Work *g_scene_work;
extern Oef2Hdr g_effect_oef2_data;
extern void mesh_draw_animated_uv(void *, void *, float *, float *, u64, float, float, s32);

void metamorphosis2_uv_shell_task(P8Task *a0)
{
    float m0[16];
    float m1[16];
    Metamorphosis2Work *w = g_scene_work;
    s32 alpha;
    void *chr;
    u64 tex;
    float f;

    if (w->fadeOutFrames <= 0) {
        effect_task_free(a0);
        return;
    }

    if (w->fadeInFrames > 0) {
        w->fadeInFrames--;
        alpha = ((w->fadeInDuration - w->fadeInFrames) * 80) / w->fadeInDuration;
    } else {
        w->fadeOutFrames--;
        alpha = (w->fadeOutFrames * 80) / w->fadeOutDuration;
    }

    f = w->uvScroll - 0.015f;
    w->uvScroll = f;
    if (f < 0.0f) {
        w->uvScroll = f + 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    chr = effect_target_get_handle(-1);
    tex = oef2Texture(&g_effect_oef2_data, 6)->header.tex0;
    sceVu0UnitMatrix(m1);
    effect_target_get_root_mtx(-1, m0);
    mesh_draw_animated_uv(chr, g_caster_mdc, m0, m1, tex, 0.0f, w->uvScroll, alpha);
    effect_gs_restore_test_zbuf();
}

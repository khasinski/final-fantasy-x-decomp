#include "shared/battle/oef_texture.h"
#include "shared/battle/resident_api.h"
#include "shell_resources.h"

typedef unsigned long u64;

extern Oef2Hdr g_effect_oef2_data;

void metamorphosis2_uv_shell_task(P8Task *task)
{
    float m0[16];
    float m1[16];
    Metamorphosis2Work *w = g_scene_work;
    s32 alpha;
    void *chr;
    u64 tex;
    float f;

    if (w->fadeOutFrames <= 0) {
        effect_task_free(task);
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
#ifdef FFX_EFFECT_JP
    tex = oef2Texture(&g_effect_oef2_data, 2)->header.tex0;
#else
    tex = oef2Texture(&g_effect_oef2_data, 6)->header.tex0;
#endif
    sceVu0UnitMatrix(m1);
    effect_target_get_root_mtx(-1, m0);
    mesh_draw_animated_uv(chr, g_caster_mdc, m0, m1, tex, 0.0f, w->uvScroll, alpha);
    effect_gs_restore_test_zbuf();
}

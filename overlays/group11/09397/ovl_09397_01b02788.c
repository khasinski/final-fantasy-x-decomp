#include "scene.h"
#include "oef_texture.h"
#include "p8_api.h"
#include "ovl_resident.h"
typedef unsigned long u64;

extern DissolveDeathWork *g_scene_work;
extern u8 *g_caster_mdc;
extern Oef2Hdr g_effect_oef2_data;
extern void mesh_draw_animated_uv(void *, void *, float *, float *, u64, float, float, s32);

void dissolve_death_uv_shell_task(P8Task *a0)
{
    float m0[16];
    float m1[16];
    DissolveDeathWork *w = g_scene_work;
    s32 alpha;
    void *chr;
    u64 tex;
    float f;

    if (w->uvFadeIn > 0) {
        w->uvFadeIn--;
        alpha = ((w->uvFadeInMax - w->uvFadeIn) * 80) / w->uvFadeInMax;
    } else {
        w->uvFadeOut--;
        alpha = (w->uvFadeOut * 80) / w->uvFadeOutMax;
    }

    f = w->uvScroll - 0.015f;
    w->uvScroll = f;
    if (f < 0.0f) {
        w->uvScroll = f + 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    chr = effect_target_get_handle(-1);
    tex = oef2Texture(&g_effect_oef2_data, 12)->header.tex0;
    sceVu0UnitMatrix(m1);
    sceVu0RotMatrixY(m1, m1, 1.5707964f);
    effect_target_get_root_mtx(-1, m0);
    mesh_draw_animated_uv(chr, g_caster_mdc, m0, m1, tex, w->uvScroll, 0.0f, alpha);
    effect_gs_restore_test_zbuf();

    if (w->uvFadeOut <= 0) {
        effect_task_free(a0);
    }
}

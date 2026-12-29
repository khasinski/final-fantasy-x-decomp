#include "common.h"
#include "shared/battle/oef_texture.h"
#include "shared/battle/resident_api.h"
#include "task_api.h"

typedef unsigned long u64;

extern u8 *g_caster_mdc;
extern Oef2Hdr g_effect_oef2_data;
extern void effect_gs_set_overlay_blend_state(void);
extern void *effect_target_get_handle(s32);
extern void effect_target_get_root_mtx(s32, float *);
extern void mesh_draw_animated_uv(s32, void *, float *, float *, u64, s32, float, float);
extern void effect_gs_restore_test_zbuf(void);

void boss_hsv_death_uv_shell_task(void *task)
{
    float m0[16];
    float m1[16];
    BossHsvDeathWork *w = g_scene_work;
    s32 alpha;
    s32 id;
    u64 tex;
    float f;

    if (w->shellInFrames > 0) {
        w->shellInFrames--;
        alpha = ((w->shellInDuration - w->shellInFrames) * 80) / w->shellInDuration;
    } else {
        w->shellOutFrames--;
        alpha = (w->shellOutFrames * 80) / w->shellOutDuration;
    }

    f = w->shellScroll + 0.01f;
    w->shellScroll = f;
    if (f > 1.0f) {
        w->shellScroll = f - 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    id = effect_target_get_handle(-1);
    tex = oef2Texture(&g_effect_oef2_data, 7)->header.tex0;
    sceVu0UnitMatrix(m1);
    effect_target_get_root_mtx(-1, m0);
    mesh_draw_animated_uv(id, g_caster_mdc, m0, m1, tex, alpha, 0.0f, w->shellScroll);
    effect_gs_restore_test_zbuf();

    if (w->shellOutFrames <= 0) {
        effect_task_free(task);
    }
}

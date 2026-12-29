#include "shared/battle/oef_texture.h"
#include "dual_texture_mesh.h"

#include "shared/battle/resident_api.h"
#include "scene.h"

/* 09517, Giga-Graviton: the shell over the model of the caster, two textures that scroll and swell in changing colours. */
typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

extern Oef2Hdr g_effect_oef2_data;

void effect_task_free(P8Task *);
void *effect_target_get_handle(s32);
void effect_target_get_root_mtx(s32, Mat4);
void effect_gs_set_test_tex1_zbuf_clamp_repeat(void);
void effect_gs_restore_test_zbuf(void);

/* level = the glow of one channel: up to the peak in the first half of the duration, back to zero in the second.
 * An inline function gives other registers. */
#define GLOW_LEVEL(level, glow, channel, elapsed) \
    level = ((glow)->twicePeak[channel] * (elapsed)) / (glow)->duration; \
    if (level > (glow)->peak[channel]) { \
        level = (glow)->peak[channel] - (level - (glow)->peak[channel]); \
    }

void giga_graviton_uv_shell_task(P8Task *task) {
    Mat4 model;
    Mat4 texture;
    Mat4 texture2;
    MeshColor color0;
    MeshColor color1;
    GigaGravitonWork *work = g_scene_work;
    ShellGlow *glow;
    s32 elapsed, r, g, b, a;
    unsigned long tex0, tex1;
    void *chr;

    if (work->shellFrames > 0) {
        work->shellFrames--;
    } else if (work->fadeFrames <= 0) {
        effect_task_free(task);
        return;
    } else {
        work->fadeFrames--;
    }

    work->scroll[0] -= 0.0035f;
    if (work->scroll[0] < 0.0f) {
        work->scroll[0] += 1.0f;
    }
    work->scroll[1] -= 0.0075f;
    if (work->scroll[1] < 0.0f) {
        work->scroll[1] += 1.0f;
    }

    glow = &work->glows[0];
    if (--glow->remaining < 0) {
        s32 random = (rand() % 21) + 20;
        glow->duration = random;
        glow->remaining = random;
        random = rand() % 33;
        glow->peak[0] = random;
        glow->twicePeak[0] = random * 2;
        glow->peak[1] = 32;
        glow->twicePeak[1] = 64;
        glow->peak[2] = 0;
        glow->twicePeak[2] = 0;
        random = (rand() % 101) + 28;
        glow->peak[3] = random;
        glow->twicePeak[3] = random * 2;
    }

    {
        s32 firstElapsed = glow->duration - glow->remaining;
        GLOW_LEVEL(a, glow, 3, firstElapsed);
        a = (a * work->fadeFrames) / work->fadeDuration;
        GLOW_LEVEL(r, glow, 0, firstElapsed);
        GLOW_LEVEL(g, glow, 1, firstElapsed);
        GLOW_LEVEL(b, glow, 2, firstElapsed);
        color0.rgba[0] = r + 32;
        color0.rgba[1] = g + 32;
        color0.rgba[2] = b + 32;
        color0.rgba[3] = a;
    }

    glow = &work->glows[1];
    if (--glow->remaining < 0) {
        s32 random = (rand() % 21) + 20;
        glow->duration = random;
        glow->remaining = random;
        glow->peak[0] = 0;
        glow->twicePeak[0] = 0;
        glow->peak[1] = 0;
        glow->twicePeak[1] = 0;
        random = rand() % 49;
        glow->peak[2] = random;
        glow->twicePeak[2] = random * 2;
        random = (rand() % 101) + 28;
        glow->peak[3] = random;
        glow->twicePeak[3] = random * 2;
    }

    elapsed = glow->duration - glow->remaining;
    GLOW_LEVEL(a, glow, 3, elapsed);
    a = (a * work->fadeFrames) / work->fadeDuration;
    GLOW_LEVEL(r, glow, 0, elapsed);
    GLOW_LEVEL(g, glow, 1, elapsed);
    GLOW_LEVEL(b, glow, 2, elapsed);
    color1.rgba[0] = r + 80;
    color1.rgba[1] = g + 80;
    color1.rgba[2] = b + 128;
    color1.rgba[3] = a;

    tex0 = oef2Texture(&g_effect_oef2_data, 2)->header.tex0;
    tex1 = oef2Texture(&g_effect_oef2_data, 10)->header.tex0;
    chr = effect_target_get_handle(-1);
    effect_target_get_root_mtx(-1, model);
    sceVu0UnitMatrix(texture);
    sceVu0RotMatrixZ(texture, texture, 3.1415927f);
    sceVu0RotMatrixY(texture, texture, -1.5707964f);
    sceVu0UnitMatrix(texture2);
    sceVu0RotMatrixY(texture2, texture2, -1.5707964f);
    effect_gs_set_test_tex1_zbuf_clamp_repeat();
    mesh_draw_dual_scrolling_uv(chr, g_caster_mdc, model, texture, texture2, tex0, tex1, &color0, &color1, work->scroll[0], 0.0f, work->scroll[1], 0.0f);
    effect_gs_restore_test_zbuf();
}

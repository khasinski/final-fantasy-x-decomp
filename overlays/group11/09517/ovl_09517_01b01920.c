#include "oef_texture.h"
#include "../../dual_texture_mesh.h"

#include "ovl_resident.h"
#include "scene.h"

typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

extern Oef2Hdr g_effect_oef2_data;

void effect_task_free(P8Task *);
void *effect_target_get_handle(s32);
void effect_target_get_root_mtx(s32, Mat4);
void effect_gs_set_test_tex1_zbuf_texa(void);
void effect_gs_restore_test_zbuf(void);

void giga_graviton_uv_shell_task(P8Task *task) {
    Mat4 model;
    Mat4 texture;
    Mat4 texture2;
    MeshColor col1;
    MeshColor col2;
    GigaGravitonWork *work = g_scene_work;
    ShellGlow *glow;
    s32 dt, r, g, b, a;
    unsigned long tex_reg1, tex_reg2;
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
    if (--work->glows[0].remaining < 0) {
        s32 v = (rand() % 21) + 20;
        glow->duration = v;
        work->glows[0].remaining = v;
        v = rand() % 33;
        glow->peak[0] = v;
        glow->twicePeak[0] = v * 2;
        glow->peak[1] = 32;
        glow->twicePeak[1] = 64;
        glow->peak[2] = 0;
        glow->twicePeak[2] = 0;
        v = (rand() % 101) + 28;
        glow->peak[3] = v;
        glow->twicePeak[3] = v * 2;
    }

    {
        s32 dt1 = glow->duration - work->glows[0].remaining;
        a = (glow->twicePeak[3] * dt1) / glow->duration;
        if (a > glow->peak[3]) {
            a = glow->peak[3] - (a - glow->peak[3]);
        }
        a = (a * work->fadeFrames) / work->fadeDuration;
        r = (glow->twicePeak[0] * dt1) / glow->duration;
        if (r > glow->peak[0]) {
            r = glow->peak[0] - (r - glow->peak[0]);
        }
        g = (glow->twicePeak[1] * dt1) / glow->duration;
        if (g > glow->peak[1]) {
            g = glow->peak[1] - (g - glow->peak[1]);
        }
        b = (glow->twicePeak[2] * dt1) / glow->duration;
        if (b > glow->peak[2]) {
            b = glow->peak[2] - (b - glow->peak[2]);
        }
        col1.rgba[0] = r + 32;
        col1.rgba[1] = g + 32;
        col1.rgba[2] = b + 32;
        col1.rgba[3] = a;
    }

    glow = &work->glows[1];
    if (--work->glows[1].remaining < 0) {
        s32 v = (rand() % 21) + 20;
        glow->duration = v;
        work->glows[1].remaining = v;
        glow->peak[0] = 0;
        glow->twicePeak[0] = 0;
        glow->peak[1] = 0;
        glow->twicePeak[1] = 0;
        v = rand() % 49;
        glow->peak[2] = v;
        glow->twicePeak[2] = v * 2;
        v = (rand() % 101) + 28;
        glow->peak[3] = v;
        glow->twicePeak[3] = v * 2;
    }

    dt = glow->duration - work->glows[1].remaining;
    a = (glow->twicePeak[3] * dt) / glow->duration;
    if (a > glow->peak[3]) {
        a = glow->peak[3] - (a - glow->peak[3]);
    }
    a = (a * work->fadeFrames) / work->fadeDuration;
    r = (glow->twicePeak[0] * dt) / glow->duration;
    if (r > glow->peak[0]) {
        r = glow->peak[0] - (r - glow->peak[0]);
    }
    g = (glow->twicePeak[1] * dt) / glow->duration;
    if (g > glow->peak[1]) {
        g = glow->peak[1] - (g - glow->peak[1]);
    }
    b = (glow->twicePeak[2] * dt) / glow->duration;
    if (b > glow->peak[2]) {
        b = glow->peak[2] - (b - glow->peak[2]);
    }
    col2.rgba[0] = r + 80;
    col2.rgba[1] = g + 80;
    col2.rgba[2] = b + 128;
    col2.rgba[3] = a;

    tex_reg1 = oef2Texture(&g_effect_oef2_data, 2)->header.tex0;
    tex_reg2 = oef2Texture(&g_effect_oef2_data, 10)->header.tex0;
    chr = effect_target_get_handle(-1);
    effect_target_get_root_mtx(-1, model);
    sceVu0UnitMatrix(texture);
    sceVu0RotMatrixZ(texture, texture, 3.1415927f);
    sceVu0RotMatrixY(texture, texture, -1.5707964f);
    sceVu0UnitMatrix(texture2);
    sceVu0RotMatrixY(texture2, texture2, -1.5707964f);
    effect_gs_set_test_tex1_zbuf_texa();
    mesh_draw_dual_scrolling_uv(chr, g_caster_mdc, model, texture, texture2, tex_reg1, tex_reg2, &col1, &col2, work->scroll[0], 0.0f, work->scroll[1], 0.0f);
    effect_gs_restore_test_zbuf();
}

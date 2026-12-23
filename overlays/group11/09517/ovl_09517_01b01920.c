#include "oef_texture.h"
#include "../../dual_texture_mesh.h"

#include "ovl_resident.h"
typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

typedef struct {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
} Ovl09517Col;

typedef struct {
    u8 pad00[0x600];
    Ovl09517Col c600;
    Ovl09517Col c628;
    float f650;
    float f654;
    s32 w658;
    s32 w65C;
    s32 w660;
} Ovl09517Work;

extern Ovl09517Work *D_01B087B0;
extern MdcHdr *D_01B087B4;
extern Oef2Hdr D_01B0DF20;

void effect_task_free(void);
void *effect_target_get_handle(s32);
void effect_target_get_root_mtx(s32, Mat4);
void effect_gs_set_test_tex1_zbuf_texa(void);
void effect_gs_restore_test_zbuf(void);

void giga_graviton_uv_shell_task(void) {
    Mat4 m10;
    Mat4 m50;
    Mat4 m90;
    MeshColor col1;
    MeshColor col2;
    Ovl09517Work *work = D_01B087B0;
    Ovl09517Col *c;
    s32 dt, r, g, b, a;
    unsigned long t1, t2;
    void *s3;

    if (work->w658 > 0) {
        work->w658--;
    } else if (work->w660 <= 0) {
        effect_task_free();
        return;
    } else {
        work->w660--;
    }

    work->f650 -= 0.0035f;
    if (work->f650 < 0.0f) {
        work->f650 += 1.0f;
    }
    work->f654 -= 0.0075f;
    if (work->f654 < 0.0f) {
        work->f654 += 1.0f;
    }

    c = &work->c600;
    if (--work->c600.w00 < 0) {
        s32 v = (func_002EFD78() % 21) + 20;
        c->w04 = v;
        work->c600.w00 = v;
        v = func_002EFD78() % 33;
        c->w18 = v;
        c->w08 = v * 2;
        c->w1C = 32;
        c->w0C = 64;
        c->w20 = 0;
        c->w10 = 0;
        v = (func_002EFD78() % 101) + 28;
        c->w24 = v;
        c->w14 = v * 2;
    }

    {
        s32 dt1 = c->w04 - work->c600.w00;
        a = (c->w14 * dt1) / c->w04;
        if (a > c->w24) {
            a = c->w24 - (a - c->w24);
        }
        a = (a * work->w660) / work->w65C;
        r = (c->w08 * dt1) / c->w04;
        if (r > c->w18) {
            r = c->w18 - (r - c->w18);
        }
        g = (c->w0C * dt1) / c->w04;
        if (g > c->w1C) {
            g = c->w1C - (g - c->w1C);
        }
        b = (c->w10 * dt1) / c->w04;
        if (b > c->w20) {
            b = c->w20 - (b - c->w20);
        }
        col1.rgba[0] = r + 32;
        col1.rgba[1] = g + 32;
        col1.rgba[2] = b + 32;
        col1.rgba[3] = a;
    }

    c = &work->c628;
    if (--work->c628.w00 < 0) {
        s32 v = (func_002EFD78() % 21) + 20;
        c->w04 = v;
        work->c628.w00 = v;
        c->w18 = 0;
        c->w08 = 0;
        c->w1C = 0;
        c->w0C = 0;
        v = func_002EFD78() % 49;
        c->w20 = v;
        c->w10 = v * 2;
        v = (func_002EFD78() % 101) + 28;
        c->w24 = v;
        c->w14 = v * 2;
    }

    dt = c->w04 - work->c628.w00;
    a = (c->w14 * dt) / c->w04;
    if (a > c->w24) {
        a = c->w24 - (a - c->w24);
    }
    a = (a * work->w660) / work->w65C;
    r = (c->w08 * dt) / c->w04;
    if (r > c->w18) {
        r = c->w18 - (r - c->w18);
    }
    g = (c->w0C * dt) / c->w04;
    if (g > c->w1C) {
        g = c->w1C - (g - c->w1C);
    }
    b = (c->w10 * dt) / c->w04;
    if (b > c->w20) {
        b = c->w20 - (b - c->w20);
    }
    col2.rgba[0] = r + 80;
    col2.rgba[1] = g + 80;
    col2.rgba[2] = b + 128;
    col2.rgba[3] = a;

    t1 = oef2Texture(&D_01B0DF20, 2)->header.tex0;
    t2 = oef2Texture(&D_01B0DF20, 10)->header.tex0;
    s3 = effect_target_get_handle(-1);
    effect_target_get_root_mtx(-1, m10);
    sceVu0UnitMatrix(m50);
    sceVu0RotMatrixZ(m50, m50, 3.14159274f);
    sceVu0RotMatrixY(m50, m50, -1.57079637f);
    sceVu0UnitMatrix(m90);
    sceVu0RotMatrixY(m90, m90, -1.57079637f);
    effect_gs_set_test_tex1_zbuf_texa();
    mesh_draw_dual_scrolling_uv(s3, D_01B087B4, m10, m50, m90, t1, t2, &col1, &col2, work->f650, 0.0f, work->f654, 0.0f);
    effect_gs_restore_test_zbuf();
}

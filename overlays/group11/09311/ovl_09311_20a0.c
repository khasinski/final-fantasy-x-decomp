#include "vu0.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    sceVu0FMATRIX m;
    float f40[4];
    Vec4 pos;
} Ovl65C0_09311;

extern Ovl65C0_09311 g_caster_shrink;
extern float g_orb_normal_rot_x;
extern float g_orb_normal_rot_y;

extern void mesh_draw_lit_dual_mode(void *, void *, void *, int, int);
extern void effect_gs_restore_test_zbuf(void);
extern void effect_copy_screen_camera_mtx(void *, void *);

static __inline__ void wrap_angle(float *p, float d)
{
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void orb_death_mesh_draw_cb(void *arg0, void *arg1)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX m2;
    sceVu0FMATRIX m3;
    void *p_m2;
    void *res;

    if (g_orb_scale <= 0.0f) {
        return;
    }
    g_orb_alpha += 1;
    if (g_orb_alpha > 128) {
        g_orb_alpha = 128;
    }
    {
        Ovl65C0_09311 *s0 = &g_caster_shrink;
        sceVu0UnitMatrix(m0);
        m0[2][2] = g_orb_scale;
        m0[1][1] = g_orb_scale;
        m0[0][0] = g_orb_scale;
        {
            u_long128 *dst = (u_long128 *)m0[3];
            u_long128 *src = (u_long128 *)&s0->pos;
            MMI_COPY_VEC_A3(dst, src);
        }
    }
    p_m2 = m2;
    m0[3][1] += g_orb_scale * (40.0f / 0.085f);
    effect_copy_screen_camera_mtx(m1, p_m2);
    wrap_angle(&g_orb_normal_rot_x, 3.1415927f / 50.0f);
    wrap_angle(&g_orb_normal_rot_y, 3.1415927f / 40.0f);
    sceVu0UnitMatrix(m3);
    sceVu0MulMatrix(m3, p_m2, m3);
    sceVu0RotMatrixX(m3, m3, g_orb_normal_rot_x);
    sceVu0RotMatrixY(m3, m3, g_orb_normal_rot_y);
    m3[3][0] = 0.0f;
    m3[3][1] = 0.0f;
    m3[3][2] = 0.0f;
    res = op_oef2_a_get(&g_effect_oef2_data, 4, 0);
    mesh_draw_lit_dual_mode(res, m0, m3, g_orb_alpha, 1);
    mesh_draw_lit_dual_mode(res, m0, m3, g_orb_alpha / 2, 0);
    effect_gs_restore_test_zbuf();
}

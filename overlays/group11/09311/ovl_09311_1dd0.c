#include "vu0.h"
#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
#include "externs.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 m[4];
    float f40;
    float f44;
    float f48;
    float f4C;
    Vec4 pos;
    float f60;
    float f64;
    float f68;
    int w6C;
} Ovl65C0_09311_1dd0;

extern Ovl65C0_09311_1dd0 g_caster_shrink;
extern int g_orb_draw_hook_id;

extern void effect_target_bindeff_off(int);
extern void effect_target_set_visible(int, void *);
extern void effect_target_make_scale_mtx(int, void *);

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

void orb_death_spin_scale_task(void)
{
    sceVu0FMATRIX m;
    Ovl65C0_09311_1dd0 *s1 = &g_caster_shrink;

    if (s1->w6C > 0) {
        s1->w6C -= 1;
        if (s1->w6C == 0) {
            effect_target_bindeff_off(-1);
        }
        return;
    }
    if (s1->f64 == 0.0f) {
        return;
    }
    wrap_angle(&s1->f40, s1->f60);
    wrap_angle(&s1->f44, s1->f60);
    wrap_angle(&s1->f48, s1->f60);
    s1->f64 += s1->f68;
    if (s1->f64 < 0.0f) {
        s1->f64 = 0.0f;
        s1->f68 = 0.0f;
    }
    g_orb_scale -= 0.085f / 90.0f;
    if (s1->f64 == 0.0f) {
        effect_target_set_org_mtx(-1, 0);
        effect_target_set_visible(-1, 0);
        g_orb_scale = 0.0f;
        op_func_after_ot3d_free(g_orb_draw_hook_id);
        g_orb_draw_hook_id = -1;
    }
    s1->pos.y += 0.4f;
    effect_target_make_scale_mtx(-1, m);
    sceVu0RotMatrixZ(s1->m, m, s1->f48);
    sceVu0RotMatrixX(s1->m, s1->m, s1->f40);
    sceVu0RotMatrixY(s1->m, s1->m, s1->f44);
    sceVu0ScaleVectorXYZ(&s1->m[0], &s1->m[0], s1->f64);
    sceVu0ScaleVectorXYZ(&s1->m[1], &s1->m[1], s1->f64);
    sceVu0ScaleVectorXYZ(&s1->m[2], &s1->m[2], s1->f64);
    {
        u_long128 *dst = (u_long128 *)&s1->m[3];
        u_long128 *src = (u_long128 *)&s1->pos;
        MMI_COPY_VEC_A3(dst, src);
    }
}

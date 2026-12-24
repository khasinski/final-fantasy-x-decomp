#include "vu0.h"
#include "caster_shrink.h"
#include "p8_math.h"
#include "ffx/op_timed.h"
#include "ovl_resident.h"
#include "externs.h"

typedef float sceVu0FMATRIX[4][4];

extern int g_orb_draw_hook_id;

extern void effect_target_bindeff_off(int);
extern void effect_target_set_visible(int, void *);
extern void effect_target_make_scale_mtx(int, void *);

void orb_death_spin_scale_task(void)
{
    sceVu0FMATRIX m;
    CasterShrink_09311 *s1 = &g_caster_shrink;

    if (s1->delay > 0) {
        s1->delay -= 1;
        if (s1->delay == 0) {
            effect_target_bindeff_off(-1);
        }
        return;
    }
    if (s1->scale == 0.0f) {
        return;
    }
    wrap_angle(&s1->rot[0], s1->spinStep);
    wrap_angle(&s1->rot[1], s1->spinStep);
    wrap_angle(&s1->rot[2], s1->spinStep);
    s1->scale += s1->scaleStep;
    if (s1->scale < 0.0f) {
        s1->scale = 0.0f;
        s1->scaleStep = 0.0f;
    }
    g_orb_scale -= 0.085f / 90.0f;
    if (s1->scale == 0.0f) {
        effect_target_set_org_mtx(-1, 0);
        effect_target_set_visible(-1, 0);
        g_orb_scale = 0.0f;
        op_func_after_ot3d_free(g_orb_draw_hook_id);
        g_orb_draw_hook_id = -1;
    }
    s1->pos[1] += 0.4f;
    effect_target_make_scale_mtx(-1, m);
    sceVu0RotMatrixZ(s1->mtx, m, s1->rot[2]);
    sceVu0RotMatrixX(s1->mtx, s1->mtx, s1->rot[0]);
    sceVu0RotMatrixY(s1->mtx, s1->mtx, s1->rot[1]);
    sceVu0ScaleVectorXYZ(s1->mtx[0], s1->mtx[0], s1->scale);
    sceVu0ScaleVectorXYZ(s1->mtx[1], s1->mtx[1], s1->scale);
    sceVu0ScaleVectorXYZ(s1->mtx[2], s1->mtx[2], s1->scale);
    {
        u_long128 *dst = (u_long128 *)s1->mtx[3];
        u_long128 *src = (u_long128 *)s1->pos;
        MMI_COPY_VEC_A3(dst, src);
    }
}

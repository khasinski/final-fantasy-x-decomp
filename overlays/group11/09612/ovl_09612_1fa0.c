#include "effect_camera.h"
#include "particle_part_scene.h"

#include "ovl_resident.h"
#include "vu0.h"
static inline void copy_vec(void *src, void *dst)
{
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc emits src addiu s0,s0,48 before dst addiu s1,s1,5376 (merging swaps their order). */
    MMI_COPY_LQ_A3_SRC(src);
    MMI_COPY_SQ_A3(dst);
}

extern PartScene9612 *D_01B0A568;

extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

void ifrit_summon_camera_init(void)
{
    PartScene9612 *s = D_01B0A568;
    EffectCamera *p;

    effect_camera_init(0);
    p = effect_camera_get_slot(0);
    p->useTransform = 1;
    sceVu0UnitMatrix(p);
    sceVu0RotMatrixY(p, p, s->f1800);
    copy_vec(s->vec1500, p->transform.m[3]);
}

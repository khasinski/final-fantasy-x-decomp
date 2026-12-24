#include "particle_part_scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern PartScene9348 *g_scene_work;
extern u8 g_particle_mgr_cfg1[];
extern u8 g_particle_mgr_cfg2[];

extern P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);

void ifrit_summon_rock_pillars_start(void) {
    PartScene9348 *s = g_scene_work;
    P8PObj *obj;
    float f1840 = s->f1840;
    float y;

    obj = &s->parts.objects[3];
    particle_mgr_start(g_particle_mgr_cfg1, obj, 0, 0.04f, 0, 0, 0);
    copy_vec(obj->trans.f, s->vec1580);
    obj->rot.v.y = f1840;
    obj->trans.f[1] += 65.0f;

    obj = &s->parts.objects[5];
    particle_mgr_start(g_particle_mgr_cfg2, obj, 0, 0.04f, 0, 0, 0);
    copy_vec(obj->trans.f, s->vec1580);
    obj->rot.v.y = f1840;
    obj->trans.f[1] += 65.0f;

    s->phase = 0.0f;
    y = s->vec1540[1] + 1.5f;
    s->vec1540[1] = y;
    s->vec14E0[1] = y;
}

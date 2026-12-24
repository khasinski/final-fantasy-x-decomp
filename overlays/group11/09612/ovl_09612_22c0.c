#include "particle_part_scene.h"
#include "vu0.h"

extern PartScene9612 *g_scene_work;
extern u8 g_particle_mgr_cfg1[];
extern u8 g_particle_mgr_cfg2[];

P8PObj *particle_mgr_start(void *, P8PObj *, int, int, int, P8PObjFn, float);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void dark_ifrit_summon_rock_pillars_start(void) {
    PartScene9612 *s0 = g_scene_work;
    P8PObj *s2 = &s0->parts.objects[3];
    float f22 = s0->f1800;

    particle_mgr_start(g_particle_mgr_cfg1, s2, 0, 0, 0, 0, 0.04f);
    copy_vec(s2->trans.f, s0->vec1520);
    s2->rot.v.y = f22;
    s2->trans.f[1] += 65.0f;

    s2 = &s0->parts.objects[5];
    particle_mgr_start(g_particle_mgr_cfg2, s2, 0, 0, 0, 0, 0.04f);
    copy_vec(s2->trans.f, s0->vec1520);
    s2->rot.v.y = f22;
    s2->trans.f[1] += 65.0f;
    s0->phase = 0.0f;
}

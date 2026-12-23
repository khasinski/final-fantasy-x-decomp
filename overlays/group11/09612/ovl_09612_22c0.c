#include "particle_part_scene.h"
#include "vu0.h"

extern PartScene9612 *D_01B0A568;
extern u8 D_01B0A408[];
extern u8 D_01B0A448[];

P8PObj *particle_mgr_start(void *, P8PObj *, int, int, int, P8PObjFn, float);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void dark_ifrit_summon_rock_pillars_start(void) {
    PartScene9612 *s0 = D_01B0A568;
    P8PObj *s2 = &s0->parts.objects[3];
    float f22 = s0->f1800;

    particle_mgr_start(D_01B0A408, s2, 0, 0, 0, 0, 0.04f);
    copy_vec(s2->trans.f, s0->vec1520);
    s2->rot.v.y = f22;
    s2->trans.f[1] += 65.0f;

    s2 = &s0->parts.objects[5];
    particle_mgr_start(D_01B0A448, s2, 0, 0, 0, 0, 0.04f);
    copy_vec(s2->trans.f, s0->vec1520);
    s2->rot.v.y = f22;
    s2->trans.f[1] += 65.0f;
    s0->phase = 0.0f;
}

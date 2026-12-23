#include "three_pass_mesh_state.h"
#include "vu0.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09630 *g_scene_work;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);

void dark_shiva_summon_descent_start(void) {
    MeshEffect09630 *s0 = g_scene_work;
    P8PObj *s1 = &s0->objects[2];
    float *s3;
    P8Vec *s2;

    particle_mgr_start(&g_particle_mgr, s1, 2, 0, 0, 0, 0.2f);
    MMI_COPY_VEC_A3(s1->trans.f, s0->restorePosition.f);
    *(s1->rot.f + 1) = s0->heading;
    *(s1->trans.f + 1) -= 120.0f;
    s3 = s0->poses[0].position.f;
    MMI_COPY_VEC_A3(s3, s0->restorePosition.f);
    s2 = s0->transforms[1].r;
    s0->poses[0].position.v.y -= 100.0f;
    effect_target_set_org_mtx(1, s2);
    MMI_COPY_VEC_A3(s0->poses[1].rotation.f, s0->poses[0].rotation.f);
    MMI_COPY_VEC_A3(s0->poses[1].position.f, s3);
    effect_target_make_scale_rot_mtx(1, s2, s0->poses[1].rotation.f);
    MMI_COPY_VEC_A3(s0->transforms[1].r[3].f, s0->poses[1].position.f);
}

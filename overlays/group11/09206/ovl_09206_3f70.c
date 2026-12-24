#include "three_pass_mesh_state.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern MeshEffect09206 *g_scene_work;
extern P8PppMgr g_particle_mgr;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);

void shiva_summon_descent_start(void) {
    MeshEffect09206 *s = g_scene_work;
    P8PObj *obj = &s->objects[2];
    P8Vec *p8d0;

    particle_mgr_start(&g_particle_mgr, obj, 2, 0.2f, 0, 0, 0);
    copy_vec(obj->trans.f, s->restorePosition.f);
    obj->rot.v.y = s->heading;
    obj->trans.v.y -= 120.0f;

    copy_vec(s->poses[1].position.f, s->restorePosition.f);
    s->poses[1].position.v.y -= 100.0f;

    p8d0 = s->transforms[2].r;
    effect_target_set_org_mtx(1, p8d0);
    copy_vec(s->poses[2].rotation.f, s->poses[1].rotation.f);
    copy_vec(s->poses[2].position.f, s->poses[1].position.f);
    effect_target_make_scale_rot_mtx(1, p8d0, s->poses[2].rotation.f);
    copy_vec(s->transforms[2].r[3].f, s->poses[2].position.f);
}

#include "group11/09206_shiva_summon/three_pass_mesh_state.h"
#include "vu0.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09630 *g_scene_work;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);

void dark_shiva_summon_descent_start(void) {
    MeshEffect09630 *work = g_scene_work;
    P8PObj *obj = &work->objects[2];
    float *pose_pos;
    P8Vec *target_mtx;

    particle_mgr_start(&g_particle_mgr, obj, 2, 0.2f, 0, 0, 0);
    MMI_COPY_VEC_A3(obj->trans.f, work->restorePosition.f);
    *(obj->rot.f + 1) = work->heading;
    *(obj->trans.f + 1) -= 120.0f;
    pose_pos = work->poses[0].position.f;
    MMI_COPY_VEC_A3(pose_pos, work->restorePosition.f);
    target_mtx = work->transforms[1].r;
    work->poses[0].position.v.y -= 100.0f;
    effect_target_set_org_mtx(1, target_mtx);
    MMI_COPY_VEC_A3(work->poses[1].rotation.f, work->poses[0].rotation.f);
    MMI_COPY_VEC_A3(work->poses[1].position.f, pose_pos);
    effect_target_make_scale_rot_mtx(1, target_mtx, work->poses[1].rotation.f);
    MMI_COPY_VEC_A3(work->transforms[1].r[3].f, work->poses[1].position.f);
}

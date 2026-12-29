#include "group11/09206_shiva_summon/three_pass_mesh_state.h"
#include "vu0.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09630 *g_scene_work;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);

void shiva_summon_ice_pillar_start(void) {
    MeshEffect09630 *work = g_scene_work;
    P8PObj *obj = &work->objects[3];
    BlurTrack *blur_track;
    ParticleShake *p;

    particle_mgr_start(&g_particle_mgr, obj, 3, 0.12f, 0, 0, 0);
    MMI_COPY_VEC_A3(obj->trans.f, work->emissionPosition.f);
    *(obj->rot.f + 1) = work->heading;
    *(obj->trans.f + 1) -= 1.0f;

    blur_track = &work->blur;
    blur_track->onFinish = 0;
    blur_track->start = 0x50;
    blur_track->end = 0;
    blur_track->delay = 0x14;
    effect_screen_blur_start(blur_track, 0x3C);

    p = &work->shake;
    effect_screen_shake_start(p, 0x28);
    p->curve[0][0] = 1.0f;
    p->curve[0][1] = 1.0f;
    p->curve[0][2] = 0.0f;
    p->curve[1][0] = 4.0f;
    p->curve[1][1] = 4.0f;
    p->curve[1][2] = 0.0f;
    p->delay = 0x14;
    p->flags |= 3;
}

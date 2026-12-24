#include "three_pass_mesh_state.h"
#include "vu0.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09630 *g_scene_work;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);

void shiva_summon_ice_pillar_start(void) {
    MeshEffect09630 *s0 = g_scene_work;
    P8PObj *s1 = &s0->objects[3];
    BlurTrack *v1;
    ParticleShake *p;

    particle_mgr_start(&g_particle_mgr, s1, 3, 0, 0, 0, 0.12f);
    MMI_COPY_VEC_A3(s1->trans.f, s0->emissionPosition.f);
    *(s1->rot.f + 1) = s0->heading;
    *(s1->trans.f + 1) -= 1.0f;

    v1 = &s0->blur;
    v1->onFinish = 0;
    v1->start = 0x50;
    v1->end = 0;
    v1->delay = 0x14;
    effect_screen_blur_start(v1, 0x3C);

    p = &s0->shake;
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

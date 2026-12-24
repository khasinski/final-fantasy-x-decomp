#include "three_pass_mesh_state.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern P8PppMgr g_particle_mgr;
extern MeshEffect09206 *g_scene_work;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);

void shiva_summon_ice_pillar_start(void) {
    MeshEffect09206 *s = g_scene_work;
    P8PObj *obj = &s->objects[3];
    BlurTrack *p1;
    ParticleShake *p2;

    particle_mgr_start(&g_particle_mgr, obj, 3, 0.12f, 0, 0, 0);
    copy_vec(obj->trans.f, s->emissionPosition.f);
    *(obj->rot.f + 1) = s->heading;
    obj->trans.v.y -= 1.0f;

    p1 = &s->blur;
    p1->delay = 20;
    p1->start = 80;
    p1->onFinish = 0;
    p1->end = 0;
    effect_screen_blur_start(p1, 60);

    p2 = &s->shake;
    effect_screen_shake_start(p2, 40);
    p2->curve[0][0] = 1.0f;
    p2->curve[0][1] = 1.0f;
    p2->curve[0][2] = 0.0f;
    p2->curve[1][0] = 4.0f;
    p2->curve[1][1] = 4.0f;
    p2->curve[1][2] = 0.0f;
    p2->delay = 20;
    p2->flags |= 3;
}

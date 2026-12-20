#include "three_pass_mesh_state.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

extern P8PppMgr D_01B0C700;
extern MeshEffect09206 *D_01B0C888;

extern P8PObj *func_01B07E80(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void func_01B0B6A0(BlurTrack *, s32);
extern void func_01B0B7A8(ParticleShake *, s32);

void func_01B03E60(void) {
    MeshEffect09206 *s = D_01B0C888;
    P8PObj *obj = &s->objects[3];
    BlurTrack *p1;
    ParticleShake *p2;

    func_01B07E80(&D_01B0C700, obj, 3, 0, 0, 0, 0.12f);
    copy_vec(obj->trans.f, s->emissionPosition.f);
    *(obj->rot.f + 1) = s->heading;
    obj->trans.v.y -= 1.0f;

    p1 = &s->blur;
    p1->delay = 20;
    p1->start = 80;
    p1->onFinish = 0;
    p1->end = 0;
    func_01B0B6A0(p1, 60);

    p2 = &s->shake;
    func_01B0B7A8(p2, 40);
    p2->curve[0][0] = 1.0f;
    p2->curve[0][1] = 1.0f;
    p2->curve[0][2] = 0.0f;
    p2->curve[1][0] = 4.0f;
    p2->curve[1][1] = 4.0f;
    p2->curve[1][2] = 0.0f;
    p2->delay = 20;
    p2->flags |= 3;
}

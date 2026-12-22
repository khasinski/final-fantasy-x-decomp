#include "scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
#define COPY_VEC(dst, src) copy_vec((dst), (src))

extern void func_01B06CD8(float *a0, float *a1, s32 a2);
extern void reels_status_hit_start_with_se(SceneMotion *a0, float *a1, s32 a2);

void func_01B04A10(P8Task *a0)
{
    float v00[4];
    SceneMotion *ent = a0->arg.work;
    DirectGroup *subB = &D_01B0DCA8->subB;
    float t;
    float omt;
    s32 i;

    if (ent->remaining > 0) {
        ent->remaining--;
    }
    t = (float)ent->remaining / (float)ent->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        v00[i] = ent->end[i] * omt + ent->start[i] * t;
    }
    v00[3] = 1.0f;
    func_01B06CD8(ent->rotation, v00, 0x80);
    COPY_VEC(ent->object.trans.f, v00);
    if (ent->remaining <= 0) {
        s32 cnt;
        reels_status_hit_start_with_se(ent, ent->rotation, subB->mode);
        particle_mgr_free(&D_01B0DBE0, &ent->object);
        cnt = subB->completed;
        subB->completed = cnt + 1;
        effect_task_free(a0);
    }
}

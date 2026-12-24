#include "common.h"

#include "ovl_msg_types.h"
#include "externs.h"
extern void seed_burst_seed_task(void *);
/* Keeping void * return here: ovl_resident.h's void prototype differs by 4 insns (16 B) at 0xa0. */
extern void *sceVu0CopyVector(void *, void *);
extern void EgoVecThrow_init(void *);


typedef struct {
    void *a;
    void *b;
    void *c;
    float d;
    float e;
    s32 f;
} Args6F;

void seed_burst_seed_start(u8 *a0, void *a1, void *a2, s32 a3) {
    union {
        Args6F p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    u8 *s2 = a0 + 0x50;

    arg.p.a = a0;
    arg.p.b = (void *)seed_burst_seed_task;
    arg.p.c = a0;
    EgoTask_init(&arg.p);

    arg.p.a = g_task_tag;
    arg.p.b = a0;
    EgoTaskTag_push_back(&arg.p);

    *(s16 *)(a0 + 0x1C) = 0;
    *(float *)(a0 + 0x18) = 0.0f;
    sceVu0CopyVector(a0 + 0x210, a2);

    arg.p.a = s2;
    arg.p.b = g_scene_root;
    func_01B05C60(&arg.p);

    sceVu0CopyVector(a0 + 0x70, a1);

    {
        void *t = a0 + 0x80;
        Args6 *q = &arg.u.q;
        arg.u.q.a = a0 + 0x80;
        arg.u.q.d = s2;
        q->b = g_scene_root;
        q->c = g_root_mat;
        q->e = g_seed_rot;
        q->f = g_seed_scale;
        func_01B08CB0(q);
    }

    arg.p.a = a0 + 0x1D0;
    arg.p.b = s2;
    arg.p.c = a2;
    arg.p.d = 15.0f;
    arg.p.e = 0.05f;
    arg.p.f = 0;
    EgoVecThrow_init(&arg.p);

    *(s16 *)(a0 + 0x1E) = a3;
}

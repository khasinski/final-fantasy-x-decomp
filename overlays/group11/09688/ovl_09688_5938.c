#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 D_01B17B30[];
extern u8 D_01BFC030[];

void func_01B06F08(P8PObj *);
void func_01B066A0(void *a0);
void func_01B06CD8(void *a0, void *a1, s32 a2);
void *func_01B070D8(u32 a0);
void func_01B08688(void *a0, s32 a1);
void func_01B095D8(void *a0, s32 a1, s32 a2);
void func_01B09338(void *a0, s32 a1, void *a2, s32 a3);
void func_01B07970(void *a0);
void func_01B0ABF8(void *a0, void *a1, void *a2);
void func_01B0AAF0(void *a0, void *a1, void *a2);
float func_01B0AC98(void *a0, void *a1);
void func_01B066E8(void);
void *func_01B06578(void);
float func_002B3DB0(float f);

void func_01B05938(void)
{
    func_01B0A0B8(&D_01B0DBE0, &D_01B0DCA8->items[15]);
}

void func_01B05950(void)
{
    Scene9688 *base = D_01B0DCA8;
    P8PppMgr *dbe0;
    P8PObj *w = &base->items[5];

    dbe0 = &D_01B0DBE0;
    func_01B09C48(dbe0, w, 5, 0, 0, 0, 0.4f);
    copy_vec(base->items[5].trans.f, base->origin);
    {
        float fneg5 = -5.0f;
        float f008;
        float y;
        f008 = 0.08f;
        y = base->heading;
        w->offset.v.z = fneg5;
        w->rot.v.y = y;
        w = &base->items[32];
        func_01B09C48(dbe0, w, 32, 0, 0, 0, f008);
    }
    w->rot.v.y = base->heading;
    w->on_tick = func_01B06F08;
}

void func_01B05A30(void)
{
    Scene9688 *base = D_01B0DCA8;
    P8PObj *w = &base->items[16];

    func_01B09C48(&D_01B0DBE0, w, 16, 0, 0, 0, 0.2f);
    copy_vec(base->items[16].trans.f, base->origin);
    w->rot.v.y = base->heading;
    w->offset.v.z = -18.0f;
    w->trans.v.y += 5.0f;
}

void func_01B05AD0(void)
{
    Scene9688 *base = D_01B0DCA8;
    P8PObj *w = &base->items[2];

    func_01B09C48(&D_01B0DBE0, w, 2, 0, 0, 0, 0.1f);
    func_01B066A0(base->items[2].trans.f);
    w->rot.v.x = 0.031415928f;
    w->rot.v.y = base->heading;
    w->offset.v.y = 4.0f;
}

void func_01B05B60(P8Task *task)
{
    float tmp[4];
    SceneMotion *sub = task->arg.work;
    Scene9688 *base = D_01B0DCA8;
    FinalGroup *group = &base->subD;
    s32 rem;
    float t;
    float omt;
    s32 i;
    void *position;

    rem = sub->remaining;
    if (rem > 0) {
        rem--;
        sub->remaining = rem;
    }

    t = (float)rem / (float)sub->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        tmp[i] = sub->end[i] * omt + sub->start[i] * t;
    }
    tmp[3] = 1.0f;
    {
        float *rotation = sub->rotation;
        position = &sub->object.trans.q;
        func_01B06CD8(rotation, tmp, 128);
    }
    __asm__ volatile("lq $7, 0(%0)" : : "r"(tmp) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(position) : "memory");

    if (sub->remaining <= 0) {
        P8PObj *w;
        if (sub->target == 0) {
            for (i = 0; i < base->cur_slot->count; i++) {
                func_01B08688(func_01B070D8(base->cur_slot->targets[i]), 0);
            }
            func_01B095D8(D_01B17B30, 1, 2);
            func_01B09338(D_01BFC030, 18, sub->end, 256);
        }
        w = &sub->impact;
        func_01B09C48(&D_01B0DBE0, w, 4, 0, 0, 0, 0.4f);
        __asm__ volatile("lq $7, 0(%0)" : : "r"(sub->end) : "$7", "memory");
        __asm__ volatile("sq $7, 0(%0)" : : "r"(&w->trans.q) : "memory");
        w->rot.v.y = base->heading;
        w->trans.v.y -= 0.5f;
        func_01B0A0B8(&D_01B0DBE0, &sub->object);
        {
            FinalGroup *ab = group;
            ab->completed += 1;
        }
        func_01B09968(task);
    }
}

void func_01B05DC0(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    Scene9688 *base = D_01B0DCA8;
    FinalGroup *group = &base->subD;
    SceneMotion *sub = group->entries;
    s32 i;

    func_01B066A0(v0);
    v2[0] = 0.0f;
    v2[1] = base->heading;
    v2[2] = 0.0f;
    v2[3] = 0.0f;
    v3[3] = 1.0f;
    func_01B07970(v1);

    for (i = 0; i < 3; i++, sub++) {
        __asm__ volatile("lq $7, 0(%0)" : : "r"(v0) : "$7", "memory");
        __asm__ volatile("sq $7, 0(%0)" : : "r"(sub->start) : "memory");
        __asm__ volatile("lq $7, 0(%0)" : : "r"(v1) : "$7", "memory");
        __asm__ volatile("sq $7, 0(%0)" : : "r"(sub->end) : "memory");
        switch (i) {
        case 0:
            v3[0] = 0.0f;
            v3[1] = -15.0f;
            v3[2] = 0.0f;
            break;
        case 1:
            v3[0] = 40.0f;
            v3[1] = 10.0f;
            v3[2] = func_002B3DB0(15.0f);
            break;
        case 2:
            v3[0] = -40.0f;
            v3[1] = 10.0f;
            v3[2] = func_002B3DB0(15.0f);
            break;
        }
        func_01B0ABF8(v2, sub->end, v3);
        func_01B0AAF0(sub->rotation, sub->start, sub->end);
        sub->remaining = (s32)(func_01B0AC98(sub->start, sub->end) / 10.0f);
        if (sub->remaining < 0) {
            sub->remaining = 1;
        }
        if (i == 0) {
            sub->remaining += 2;
        }
        sub->duration = sub->remaining;
        func_01B09C48(&D_01B0DBE0, &sub->object, 3, 0, 0, 0, 0.08f);
        {
            void *dst = &sub->object.rot.q;
            __asm__ volatile("lq $7, 0(%0)" : : "r"(sub->rotation) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
        }
        sub->target = i;
        {
            P8Task *t = func_01B098E8(func_01B05B60);
            t->arg.work = sub;
            func_01B09AB0(t);
        }
    }

    group->completed = 0;
    group->count = 3;
    func_01B0A0B8(&D_01B0DBE0, &base->items[32]);
    func_01B066E8();
    func_00110540(func_01B06578(), 0.0f, 1);
}

void func_01B06040(P9Vm *task)
{
    FinalGroup *group = &D_01B0DCA8->subD;

    if (group->count == group->completed) {
        group->done = 1;
        task->state = P9_RUNNING;
    }
}

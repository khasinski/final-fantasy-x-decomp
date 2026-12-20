#include "p8_motion.h"
#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}


static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

extern u8 D_01B17B30[];
extern u8 D_01BFC030[];
extern s32 D_01B00DB0[];
extern float D_01B00DC8[];
extern P8Motion D_01B0DC88;
extern const P8MotCmd D_01B00FB8[];

void func_01B066A0(void *a0);
void func_01B07328(u32 a0, void *a1, s32 a2);
void func_01B0AAF0(void *a0, void *a1, void *a2);
float func_01B0AC98(void *a0, void *a1);
void func_01B04B40(void *a0, s32 a1);
void func_01B04A10(P8Task *);
void func_01B066E8(void);
void *func_01B06578(void);
void *func_01B070D8(s32 a0);
s32 func_001C00A0(void *a0);
void func_01B0A208(P8PObj *);
void func_01B095D8(void *a0, s32 a1, s32 a2);
void func_01B09338(void *a0, s32 a1, void *a2, s32 a3);
void func_01B06CD8(void *a0, void *a1, s32 a2);
extern void func_01B08D10(int, P8Motion *, const P8MotCmd *);
void func_01B06710(void);
float func_01B0A8A8(float f0, float f1, float f2, float f3);
void func_01B07828(s32 a0, s32 a1, void *a2);
void func_01B0D470(ColorTrack *a0, s32 a1);
void func_01B0ABF8(void *a0, void *a1, void *a2);

void func_01B04EE8(P8Task *task);
void func_01B050A0(P8Task *task);

void func_01B04B80(void)
{
    float v0[4];
    Scene9688 *base = D_01B0DCA8;
    DirectGroup *group = &base->subB;
    SceneMotion *sub = group->entries;
    s32 cnt;
    s32 i;

    cnt = base->cur_slot->count;
    func_01B066A0(v0);
    for (i = 0; i < cnt; i++, sub++) {
        u8 id = base->cur_slot->targets[i];
        copy_vec(sub->start, v0);
        func_01B07328(id, sub->end, 4);
        func_01B0AAF0(sub->rotation, sub->start, sub->end);
        sub->remaining = (s32)(func_01B0AC98(sub->start, sub->end) * 0.125f);
        if (sub->remaining < 0) {
            sub->remaining = 1;
        }
        sub->duration = sub->remaining;
        func_01B04B40(sub, group->mode);
        copy_vec(&sub->object.rot.q, sub->rotation);
        sub->index = i;
        sub->target = id;
        {
            P8Task *t = func_01B098E8(func_01B04A10);
            t->arg.work = sub;
            func_01B09AB0(t);
        }
    }
    group->count = cnt;
    group->completed = 0;
    func_01B0A0B8(&D_01B0DBE0, group->source);
    func_01B066E8();
    func_00110540(func_01B06578(), 0.0f, 1);
}

void func_01B04D18(P9Vm *task)
{
    DirectGroup *group = &D_01B0DCA8->subB;

    if (group->count == group->completed) {
        group->done = 1;
        task->state = P9_RUNNING;
    }
}

void func_01B04D48(void)
{
    Scene9688 *base = D_01B0DCA8;
    P8PObj *w = &base->items[15];

    func_01B09C48(&D_01B0DBE0, w, 15, 0, 0, 0, 0.5f);
    {
        u8 *hi;
        copy_vec(&w->trans.q, base->origin);
        hi = (u8 *)base + 0x8000;
        *(s32 *)(hi + (offsetof(Scene9688, subC.mode) - 0x8000)) = 0;
        w->rot.v.y = *(float *)(hi + (offsetof(Scene9688, heading) - 0x8000));
    }
}

void func_01B04DC8(SceneMotion *sub, float *ang)
{
    P8PObj *w = &sub->impact;
    s32 idx;
    s32 id;

    idx = func_001C00A0(func_01B070D8(-1)) - 16425;
    func_01B09C48(&D_01B0DBE0, w, D_01B00DB0[idx], 0, 0, func_01B0A208, D_01B00DC8[idx]);
    copy_vec(&w->trans.q, sub->end);
    *w->rot.f = ang[0];
    *(w->rot.f + 1) = ang[1];
    {
        u8 *p120 = func_01B070D8(sub->target);
        Scene9688 *base;
        s32 flag;
        /* DEBT(ORDER): Form the vector pointer separately from the v1 temporary. */
        w->param.chr = (s32)p120;
        base = D_01B0DCA8;
        /* DEBT(ORDER): Adjust the work base before accessing the next field. */
        flag = base->subC.mode;
        if (flag == 0) {
            id = 13;
            func_01B095D8(D_01B17B30, 1, 0);
        } else {
            id = 11;
            func_01B095D8(D_01B17B30, 1, 1);
        }
    }
    func_01B09338(D_01BFC030, id, &w->trans.q, 256);
}

void func_01B04EE8(P8Task *task)
{
    float tmp[4];
    SceneMotion *sub = task->arg.work;
    BurstGroup *group = &D_01B0DCA8->subC;
    float a;
    s32 alpha;

    if (sub->remaining > 0) {
        sub->remaining--;
    }
    {
        float *pos = sub->start;
        float *vel;
        copy_vec(tmp, pos);
        vel = sub->velocity;
        sub->velocity[1] += 0.05f;
        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "lqc2     $vf2, 0(%1)\n"
                         "vadd.xyz $vf1, $vf1, $vf2\n"
                         "sqc2     $vf1, 0(%0)"
                         :
                         : "r"(pos), "r"(vel)
                         : "memory");
    }

    wrap_angle(&sub->rotation[0], sub->spin[0]);
    wrap_angle(&sub->rotation[1], sub->spin[2]);

    alpha = 128;
    if (sub->remaining < 20) {
        alpha = (sub->remaining * 128) / 20;
    }
    func_01B06CD8(sub->rotation, sub->start, alpha);
    if (sub->remaining <= 0) {
        group->completed += 1;
        func_01B09968(task);
    }
}

void func_01B050A0(P8Task *task)
{
    float tmp[4];
    SceneMotion *sub = task->arg.work;
    BurstGroup *group = &D_01B0DCA8->subC;
    float t;
    float omt;
    s32 i;

    if (sub->remaining > 0) {
        sub->remaining--;
        if (sub->remaining == 8) {
            func_01B08D10(-1, &D_01B0DC88, D_01B00FB8);
            group->delay = 39;
        }
        if (sub->remaining == 0) {
            func_01B06710();
        }
    }

    t = (float)sub->remaining / (float)sub->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        tmp[i] = sub->start[i] * omt + sub->end[i] * t;
    }
    tmp[1] = func_01B0A8A8(sub->start[1], sub->start[1] - 15.0f, sub->end[1], t);
    tmp[3] = 1.0f;

    if (sub->remaining <= 0) {
        group->delay -= 1;
        func_01B07828(-1, 5, tmp);
    }
    if (sub->remaining > 0) {
        func_01B06CD8(sub->rotation, tmp, 128);
    }
    if (sub->remaining <= 0 && group->delay <= 0) {
        group->completed += 1;
        func_01B09968(task);
    }
}

void func_01B05230(P8Task *task)
{
    float tmp[4];
    float v1[4];
    float v2[4];
    SceneMotion *sub = task->arg.work;
    Scene9688 *base = D_01B0DCA8;
    BurstGroup *group = &base->subC;
    s32 rem;
    float t;
    float omt;
    s32 i;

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
    func_01B06CD8(sub->rotation, tmp, 128);

    if (sub->remaining <= 0) {
        func_01B04DC8(sub, sub->rotation);
        if (group->mode == 1) {
            ColorTrack *p = &base->flash;
            s32 next_t;
            p->blend = 72;
            p->start[3] = 128;
            p->start[2] = 128;
            p->start[1] = 128;
            p->start[0] = 128;
            p->end[0] = 128;
            p->end[1] = 128;
            p->end[2] = 128;
            p->end[3] = 0;
            p->delay = 0;
            p->fix = 0;
            func_01B0D470(p, 20);
            next_t = sub->duration + 8;
            sub->duration = next_t;
            sub->remaining = next_t;
            func_01B07828(-1, 11, sub->start);
            task->top->fn = func_01B050A0;
        } else {
            float *v2a0;
            float *v2b0;
            __asm__ volatile("lq $7, 0(%0)" : : "r"(tmp) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(sub->start) : "memory");
            v2a0 = sub->velocity;
            v2[0] = 0.0f;
            v2[1] = 0.0f;
            v2[2] = 0.0f;
            v2[3] = 1.0f;
            __asm__ volatile("lq $7, 0(%0)" : : "r"(v2) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(v2a0) : "memory");
            tmp[0] = func_002B3DB0(0.5f);
            tmp[1] = -(func_002B3DB0(0.5f) + 1.0f);
            t = func_002B3DB0(0.05f) + 0.05f;
            if (t < 0.025f && t > -0.025f) {
                t = 0.05f;
            }
            {
                float c10 = 10.0f;
                float *p0;
                float *p1;
                float *p2;
                float one;
                float prod;
                p0 = sub->rotation;
                one = 1.0f;
                p1 = v2a0;
                prod = t * c10;
                p2 = tmp;
                /* DEBT(ORDER): Finish the product and third argument before the vector stores. */
                tmp[3] = one;
                /* DEBT(ORDER): Store the homogeneous component before the Z component. */
                tmp[2] = -prod;
                func_01B0ABF8(p0, p1, p2);
                func_01B0AAF0(v1, v2, tmp);
                {
                    float nz = -0.7f;
                    v2b0 = sub->v2B0;
                    /* DEBT(ORDER): Prepare the second output vector before the component stores. */
                    tmp[3] = one;
                    /* DEBT(ORDER): Store the homogeneous component before the Z component. */
                    tmp[2] = nz;
                    tmp[0] = 0.0f;
                    tmp[1] = 0.0f;
                }
            }
            __asm__ volatile("lq $7, 0(%0)" : : "r"(v2) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(v2b0) : "memory");
            func_01B0ABF8(v1, v2b0, tmp);
            __asm__ volatile("lq $7, 0(%0)" : : "r"(v2a0) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(sub->end) : "memory");
            {
                float len;
                __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                                 "vmul.xyz $vf1, $vf1, $vf1\n"
                                 "vaddy.x  $vf1x, $vf1x, $vf1y\n"
                                 "vaddz.x  $vf1x, $vf1x, $vf1z\n"
                                 "vsqrt    Q, $vf1x\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf1x, $vf0x, Q\n"
                                 "qmfc2    $7, $vf1\n"
                                 "mtc1     $7, %0"
                                 : "=f"(len)
                                 : "r"(v2a0)
                                 : "$7", "memory");
                sub->end[3] = len;
            }
            sub->spin[0] = (func_002B3DB0(0.1f) + 0.05f) * 3.1415927f;
            sub->spin[1] = -(func_002B3DF8(0.1f) + 0.05f) * 3.1415927f;
            sub->spin[2] = 0.0f;
            sub->remaining = 40;
            task->top->fn = func_01B04EE8;
        }
    }
}

void func_01B05598(void)
{
    Scene9688 *base = D_01B0DCA8;
    BurstGroup *group = &base->subC;

    if (group->mode == 1) {
        func_01B066E8();
        group->delay = 0;
    } else {
        group->delay = 0;
    }
    {
        SceneSlot *slot = base->cur_slot;
        group->next = 0;
        group->count = slot->count;
    }
    group->completed = 0;
}

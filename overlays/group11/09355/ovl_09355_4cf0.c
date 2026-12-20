#include "p8_character_path.h"

#include "ovl_resident.h"
extern int func_001B6BB0(int, P8Point *);

extern int func_01B00DF8(int);
extern int func_01B02AE8(P8Motion *);
extern P8Task *func_01B03608(P8TaskFn);
extern void func_01B03688(P8Task *);
extern void func_01B037D0(P8Task *);
extern float func_01B044E0(float, float, float, float, float, float);

void ovl_09355_4e78(P8Task *a0);

static inline void copy_vec(P8Point *dst, P8Point *src)
{
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

void ovl_09355_4cf0(P8CharacterPath *a0, int a1, P8Point *a2, int a3, float f12, float f13, float f14)
{
    P8Point v00;
    P8Point v10;
    int id;
    int i;
    P8Task *t;

    id = func_01B00DF8(a1);
    func_001B6790(id, (float *)&v00);
    copy_vec(&a0->origin, &v00);
    copy_vec(&a0->destination, a2);
    func_002DD038(&v10, a2, &v00);

    {
        float z = 0.0f;
        a0->control[0].z = z;
        a0->control[0].y = z;
        a0->control[0].x = z;
    }
    copy_vec(&a0->control[4], &v10);
    func_002DD068(&a0->control[1], &v10, f12);
    func_002DD068(&a0->control[2], &v10, f13);
    func_002DD068(&a0->control[3], &v10, f14);

    for (i = 4; i >= 0; i--) {
        a0->control[i].w = 1.0f;
    }

    a0->characterId = id;
    a0->remaining = a3;
    a0->progress = 0.0f;
    a0->increment = 1.0f / (float)a3;
    a0->onStep = 0;
    a0->onArrival = 0;
    a0->delay = 0;
    a0->flags = 0;

    t = func_01B03608(ovl_09355_4e78);
    t->group = 1;
    t->arg.work = a0;
    func_01B037D0(t);
}

void ovl_09355_4e78(P8Task *a0)
{
    P8Point pos;
    P8CharacterPath *s0 = a0->arg.work;
    int r;

    if (s0->delay > 0) {
        if (s0->flags & P8_PATH_RUN_SEQUENCE_DURING_DELAY) {
            func_01B02AE8(&s0->motion);
        }
        s0->delay--;
        return;
    }

    if (s0->remaining > 0 && --s0->remaining > 0) {
        float t = s0->progress + s0->increment;
        s0->progress = t;
        pos.x = func_01B044E0(s0->control[0].x, s0->control[1].x, s0->control[2].x, s0->control[3].x, s0->control[4].x, t);
        pos.y = func_01B044E0(s0->control[0].y, s0->control[1].y, s0->control[2].y, s0->control[3].y, s0->control[4].y, t);
        pos.z = func_01B044E0(s0->control[0].z, s0->control[1].z, s0->control[2].z, s0->control[3].z, s0->control[4].z, t);
        func_002DD020(&pos, &s0->origin, &pos);
    } else {
        copy_vec(&pos, &s0->destination);
    }

    func_001B6BB0(s0->characterId, &pos);

    if (s0->remaining >= 0) {
        if (s0->onStep != 0) {
            s0->onStep(s0);
        }
        if (s0->remaining == 0) {
            if (s0->onArrival != 0) {
                s0->onArrival(s0);
            }
            s0->remaining--;
        }
    }

    r = func_01B02AE8(&s0->motion);
    if (s0->remaining <= 0 && r == 1) {
        s0->flags |= P8_PATH_COMPLETE;
        func_01B03688(a0);
    }
}

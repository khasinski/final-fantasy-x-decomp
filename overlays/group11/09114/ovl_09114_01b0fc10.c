#include "common.h"

typedef struct {
    u8 pad00[0x1C];
    u16 cap;
    u16 stride;
    u32 base;
    u32 p24;
    u32 p28;
    u16 h2C;
    u16 h2E;
    u16 widx;
    u16 used;
    u16 ridx;
} ObjFC10;

typedef struct {
    ObjFC10 *obj;
    u16 n;
    u16 out_n1;
    u16 out_n2;
    u16 pad0A;
    u32 out_p1;
    u32 out_p2;
} ArgFC10;

void func_01B0FC10(ArgFC10 *a)
{
    ObjFC10 *o = a->obj;
    u16 n = a->n;
    u16 widx;
    u16 end;

    /* DEBT(ORDER): Finish loading the request count before the capacity check. */
    __asm__("" : "+r"(n));
    if (n > o->cap) {
        a->out_n1 = 0;
        return;
    }

    widx = o->widx;
    /* DEBT(ORDER): Load the write index before calculating the output pointer. */
    __asm__("" : "+r"(widx));
    {
        /* DEBT(REG): Keep stride in v0 for the multiply that locates the first write slot. */
        register u32 st __asm__("$2") = o->stride;
        u32 bs = o->base;
        a->out_p1 = bs + widx * st;
    }
    end = widx + n;

    if (end <= o->cap) {
        a->out_n1 = n;
        a->out_n2 = 0;
        if (end == o->cap) {
            o->widx = 0;
        } else {
            o->widx = end;
        }
    } else {
        u16 tmp1 = o->cap - widx;
        u16 tmp2 = n - (o->cap - widx);
        a->out_n1 = tmp1;
        a->out_n2 = tmp2;
        a->out_p2 = o->base;
        o->widx = end - o->cap;
    }

    if (o->used < o->cap) {
        o->used += a->n;
        if (o->used > o->cap) {
            o->used = o->cap;
        }
    } else {
        o->ridx = o->widx;
    }

    {
        u32 r0 = o->ridx;
        u32 stride2 = o->stride;
        u32 base2 = o->base;
        /* DEBT(REG): Keep the zero-extended end index in a3 across the wrap test. */
        register u32 sum16 __asm__("$7");
        /* DEBT(REG): Use a0 for the comparison result feeding the wrap branch. */
        register int cmp __asm__("$4");
        /* DEBT(REG): Use v0 for the narrowed sum before testing capacity. */
        register u16 tmp __asm__("$2");
        r0 = base2 + r0 * stride2;
        o->p24 = r0;
        tmp = o->ridx + o->used;
        sum16 = tmp;
        cmp = ((u16)sum16 > o->cap);
        if (cmp) {
            o->h2C = o->cap - o->ridx;
            o->h2E = o->used - (o->cap - o->ridx);
            o->p28 = base2;
        } else {
            o->h2C = o->used;
            o->h2E = 0;
            o->p28 = o->used * stride2 + base2;
        }
    }
}

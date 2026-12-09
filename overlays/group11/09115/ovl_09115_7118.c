#include "sprite_emitter.h"

void func_01B07118(SpriteSpawnBatch *a)
{
    SpriteRing *o = a->ring;
    u16 n = a->n;
    u16 widx;
    u16 end;

    /* DEBT(ORDER): Materialize the halfword request before the capacity check. */
    __asm__("" : "+r"(n));
    if (n > o->capacity) {
        a->out_n[0] = 0;
        return;
    }

    widx = o->writeIndex;
    /* DEBT(ORDER): Load the write index before calculating the output pointer. */
    __asm__("" : "+r"(widx));
    {
        /* DEBT(REG): Keep the stride in v0 for the write-offset multiplication. */
        register u32 st __asm__("$2") = o->stride;
        /* DEBT(REG): Keep the storage base in v1 for the first output address. */
        register u32 bs __asm__("$3") = (u32)o->storage;
        a->out_p[0] = (SpriteParticle *)(bs + widx * st);
    }
    end = widx + n;

    if (end <= o->capacity) {
        a->out_n[0] = n;
        a->out_n[1] = 0;
        if (end == o->capacity) {
            o->writeIndex = 0;
        } else {
            o->writeIndex = end;
        }
    } else {
        u16 tmp1 = o->capacity - widx;
        u16 tmp2 = n - (o->capacity - widx);
        a->out_n[0] = tmp1;
        a->out_n[1] = tmp2;
        a->out_p[1] = o->storage;
        o->writeIndex = end - o->capacity;
    }

    if (o->usedCount < o->capacity) {
        o->usedCount += a->n;
        if (o->usedCount > o->capacity) {
            o->usedCount = o->capacity;
        }
    } else {
        o->readIndex = o->writeIndex;
    }

    {
        /* DEBT(REG): Reuse v1 for the read index and the first occupied address. */
        register u32 r0 __asm__("$3") = o->readIndex;
        /* DEBT(REG): Keep the stride in t3 across both occupied-span calculations. */
        register u32 stride2 __asm__("$11") = o->stride;
        /* DEBT(REG): Both span paths reuse the storage base in t0. */
        register u32 base2 __asm__("$8") = (u32)o->storage;
        /* DEBT(REG): Hold the zero-extended span end in a3 for the wrap check. */
        register u32 sum16 __asm__("$7");
        /* DEBT(REG): Branch on the wrap comparison in a0. */
        register int cmp __asm__("$4");
        /* DEBT(REG): Form the halfword sum in v0 before the wrap check. */
        register u16 tmp __asm__("$2");
        r0 = base2 + r0 * stride2;
        o->p[0] = (SpriteParticle *)r0;
        tmp = o->readIndex + o->usedCount;
        sum16 = tmp;
        cmp = ((u16)sum16 > o->capacity);
        if (cmp) {
            o->n[0] = o->capacity - o->readIndex;
            o->n[1] = o->usedCount - (o->capacity - o->readIndex);
            o->p[1] = (SpriteParticle *)base2;
        } else {
            o->n[0] = o->usedCount;
            o->n[1] = 0;
            o->p[1] = (SpriteParticle *)(o->usedCount * stride2 + base2);
        }
    }
}

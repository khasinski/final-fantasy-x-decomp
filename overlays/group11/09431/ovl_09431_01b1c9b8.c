#include "common.h"

#include "ovl_resident.h"
typedef struct Elem1C9B8 {
    u8 pad00[0x74];
    int p74;
    u8 pad78[0x28];
} Elem1C9B8; /* 0xA0 */

typedef struct List1C9B8 {
    Elem1C9B8 elems[8];       /* 0x000..0x4FF */
    u8 pad500[0x20];          /* 0x500..0x51F */
    s32 count;                /* 0x520 (1312) */
} List1C9B8;

typedef struct Obj1C9B8 {
    u8 pad00[0x18];           /* 0x00 */
    u32 state;                /* 0x18 (24) */
    s32 timer;                /* 0x1C (28) */
    s32 interval;             /* 0x20 (32) */
    s32 rem;                  /* 0x24 (36) */
    s32 cnt[3];               /* 0x28 (40) */
    float prob[3];            /* 0x34 (52) */
    List1C9B8 *list;          /* 0x40 (64) */
} Obj1C9B8;

typedef struct Ctx1C9B8 {
    void *p00;
    Obj1C9B8 *obj;
} Ctx1C9B8;

extern int g_ptr_0730;
extern void EgoListItm_unlink(void *);
extern void g_fn_2ccc8(void *);

void total_annihilation_damage_seq_task(Ctx1C9B8 *ctx)
{
    u8 pad00[0x10];
    void *d[2];
    Obj1C9B8 *o = ctx->obj;

    (void)pad00;
retry:
    switch (o->state) {
    case 0:
        o->timer = 90;
        o->state = 1;
    case 1:
        if (o->timer <= 0) {
            o->state = 10;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10:
        o->interval = 112 / o->rem;
        o->state = 11;
        o->timer = 0;
    case 11:
        if (o->timer <= 0) {
            s32 idx;
            float r = frnd() - 0.99f;

            idx = 0;
            while (idx < o->list->count - 1 && !(r < o->prob[idx])) {
                r -= o->prob[idx];
                idx++;
            }
            MsSetDamage(g_ptr_0730, o->list->elems[idx].p74, 6);
            if (--o->rem <= 0) {
                o->state = 10000;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            o->cnt[idx]--;
            {
                s32 i;
                for (i = 0; i < o->list->count; i++) {
                    o->prob[i] = (float)o->cnt[i] / (float)o->rem;
                }
            }
            o->timer = o->interval;
        }
        break;
    case 10000:
        d[0] = ctx->p00;
        EgoListItm_unlink(&d[0]);
        d[1] = ctx->p00;
        g_fn_2ccc8(&d[1]);
        o->state = 20000;
        break;
    }
    o->timer--;
}

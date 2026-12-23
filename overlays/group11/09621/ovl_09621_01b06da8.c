#include "common.h"

#include "ovl_resident.h"
typedef struct S6DA8Sub20 {
    u8 pad00[0x54];
    s32 s54;
} S6DA8Sub20;

typedef struct S6DA8Obj {
    u8 pad00[0x18];
    s32 s18;
    u32 u1C;
    S6DA8Sub20 *p20;
} S6DA8Obj;

typedef struct S6DA8Ctx {
    void *p00;
    S6DA8Obj *obj;
} S6DA8Ctx;

extern int D_01B007B8;
extern u8 D_01B00B80[];

extern void MsEffectEndMotion(s32 a0, s32 a1);
extern void EgoListItm_unlink(void *a0);
extern void EgoTask_init(void *a0);
extern void EgoTaskTag_push_back(void *a0);

void jecht_shot_target_hit_task(S6DA8Ctx *a0)
{
    void *m0;
    S6DA8Obj *s0 = a0->obj;
    S6DA8Sub20 *p;
    s32 motion;

    switch (s0->u1C) {
    case 0:
        if (MsEffectCheckMotion(s0->p20->s54)) {
            p = s0->p20;
            motion = 24;
            goto set_motion; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 50:
        p = s0->p20;
        motion = 64;
        goto set_motion; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 51:
        if (MsEffectCheckMotion(s0->p20->s54)) {
            motion = 24;
            p = s0->p20;
            goto set_motion; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 1:
    case 52:
        if (MsEffectCheckMotion(s0->p20->s54)) {
            u32 next;
            p = s0->p20;
            motion = 25;
set_motion:
            MsEffectSetMotion(p->s54, motion);
            next = s0->u1C + 1;
            s0->u1C = next;
        }
        break;
    case 10000:
        MsSetDamage(D_01B007B8, s0->p20->s54, 2);
        {
            S6DA8Sub20 *q = s0->p20;
            MsDamageSetMotion(q->s54, 15, 1);
        }
        s0->u1C++;
        /* fallthrough */
    case 10001:
        if (MsEffectCheckMotion(s0->p20->s54)) {
            MsEffectEndMotion(s0->p20->s54, 0);
            MsEffectEndMotion(s0->p20->s54, 5);
            m0 = a0->p00;
            EgoListItm_unlink(&m0);
            s0->u1C = 20000;
        }
        break;
    }

    s0->s18--;
}

void jecht_shot_target_hit_start(S6DA8Obj *a0, S6DA8Sub20 *a1)
{
    void *m[4];

    m[0] = a0;
    m[1] = jecht_shot_target_hit_task;
    m[2] = a0;
    EgoTask_init(m);

    m[0] = D_01B00B80;
    m[1] = a0;
    EgoTaskTag_push_back(m);

    MsEffectSetMotion(a1->s54, 64);
    a0->p20 = a1;
    a0->u1C = 0;
}

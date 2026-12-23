#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x54];
    s32 p54;
} Sub28F8;

typedef struct {
    u8 pad00[0x18];
    Sub28F8 *sub;
    int flag;
} Obj28F8;

typedef struct {
    void *p00;
    Obj28F8 *obj;
} Arg28F8;

extern void MsEffectEndMotion(s32, int);
extern void EgoListItm_unlink(void **);

void meteor_caster_motion_task(Arg28F8 *a)
{
    Obj28F8 *o = a->obj;
    void *tmp;

    if (o->flag != 0) {
        return;
    }
    if (MsEffectCheckMotion(o->sub->p54) != 0) {
        Sub28F8 *sub;
        MsEffectSetMotion(o->sub->p54, 0xB3);
        sub = o->sub;
        MsEffectEndMotion(sub->p54, 6);
        tmp = a->p00;
        EgoListItm_unlink(&tmp);
    }
}

void meteor_caster_motion_start(Obj28F8 *o, Sub28F8 *sub)
{
    void *args[3];

    args[0] = o;
    args[1] = (void *)meteor_caster_motion_task;
    args[2] = o;
    EgoTask_init(args);

    args[0] = D_01B00C20;
    args[1] = o;
    EgoTaskTag_push_back(args);

    o->sub = sub;
    MsEffectSetMotion(sub->p54, 0xB2);
    o->flag = 0;
}

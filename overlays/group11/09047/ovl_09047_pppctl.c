#include "p6_overlay.h"

/* F2 TU rank 54: EgoNdPart control messages. Compiled with -O0. */

typedef struct EgoPartColArg {
    EgoNdPart *obj;
    EgoFloat4 *v;               /* 0x04 */
    u16 time;               /* 0x08 */
} EgoPartColArg;

void func_01B0AB00(register EgoPartControl *a)
{
    EgoNdPart *obj = a->obj;

    obj->delay = a->val;
}

void func_01B0AB38(register EgoPartControl *a)
{
    EgoNdPart *obj = a->obj;

    if (a->val) {
        obj->flags &= ~2;
    } else {
        obj->flags |= 2;
    }
}

void func_01B0ABA8(register EgoPartColArg *a)
{
    EgoNdPart *obj = a->obj;
    float k = 1.0f / 4096.0f;

    obj->startColor.x = obj->particle.scale[0] * k;
    obj->startColor.y = obj->particle.scale[1] * k;
    obj->startColor.z = obj->particle.scale[2] * k;
    obj->startColor.w = obj->particle.scale[3] * k;
    sceVu0CopyVector(&obj->targetColor, a->v);
    obj->remaining = obj->duration = a->time;
    obj->flags |= 1;
}

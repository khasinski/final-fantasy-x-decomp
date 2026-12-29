#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 54: EgoNdPart control messages. Compiled with -O0. */

typedef struct EgoPartColArg {
    EgoNdPart *obj;
    EgoFloat4 *v;               /* 0x04 */
    u16 time;               /* 0x08 */
} EgoPartColArg;

void EgoNdPart_set_delay(register EgoPartControl *a)
{
    EgoNdPart *obj = a->obj;

    obj->delay = a->val;
}

void EgoNdPart_set_active(register EgoPartControl *a)
{
    EgoNdPart *obj = a->obj;

    if (a->val) {
        obj->flags &= ~2;
    } else {
        obj->flags |= 2;
    }
}

void EgoNdPart_start_color_fade(register EgoPartColArg *a)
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

#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 54: EgoNdPart control messages. Compiled with -O0. */

typedef struct EgoPartColArg {
    EgoNdPart *obj;
    EgoFloat4 *v;               /* 0x04 */
    u16 time;               /* 0x08 */
} EgoPartColArg;

void EgoNdPart_set_delay(register EgoPartControl *msg)
{
    EgoNdPart *obj = msg->obj;

    obj->delay = msg->val;
}

void EgoNdPart_set_active(register EgoPartControl *msg)
{
    EgoNdPart *obj = msg->obj;

    if (msg->val) {
        obj->flags &= ~2;
    } else {
        obj->flags |= 2;
    }
}

void EgoNdPart_start_color_fade(register EgoPartColArg *msg)
{
    EgoNdPart *obj = msg->obj;
    float k = 1.0f / 4096.0f;

    obj->startColor.x = obj->particle.scale[0] * k;
    obj->startColor.y = obj->particle.scale[1] * k;
    obj->startColor.z = obj->particle.scale[2] * k;
    obj->startColor.w = obj->particle.scale[3] * k;
    sceVu0CopyVector(&obj->targetColor, msg->v);
    obj->remaining = obj->duration = msg->time;
    obj->flags |= 1;
}

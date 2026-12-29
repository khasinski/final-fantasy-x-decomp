#include "color_track.h"
/* Shared 09518-family RGBA color lerp task update (300 B, 68 containers). */

#include "shared/battle/effect_types.h"

extern void effect_task_free(P8Task *);
extern void *op_flash_ot(u8 *p, unsigned int col, u8 blend, u8 fix);

void effect_color_flash_task(P8Task *task)
{
    ColorTrack *obj = task->arg.work;
    u8 c[4];
    u32 packed;

    if (obj->delay > 0) {
        obj->delay--;
        return;
    }
    if (obj->remaining == 0) {
        if (obj->hold == 0) {
            effect_task_free(task);
            return;
        }
        obj->hold--;
    } else {
        obj->remaining--;
    }
    c[0] = (obj->start[0] * obj->remaining + obj->end[0] * (obj->duration - obj->remaining)) / obj->duration;
    c[1] = (obj->start[1] * obj->remaining + obj->end[1] * (obj->duration - obj->remaining)) / obj->duration;
    c[2] = (obj->start[2] * obj->remaining + obj->end[2] * (obj->duration - obj->remaining)) / obj->duration;
    c[3] = (obj->start[3] * obj->remaining + obj->end[3] * (obj->duration - obj->remaining)) / obj->duration;
    __builtin_memcpy(&packed, c, sizeof(packed));
    op_flash_ot(obj->packet, packed, obj->blend, obj->fix);
}

/* Shared 32-vector quadword init (124 B, 99 containers). */

#include "vu0.h"
#include "animated_trail.h"

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void animated_trail_init(AnimatedTrail *trail, ShapeAnimation *data, float *src)
{
    int i;
    int cond;

    shape_player_init(&trail->animation, data);
    trail->endColor.packed = 0;
    trail->startColor.packed = 0x80808080U;
    trail->head = 0;
    trail->startScale = 1.0f;
    trail->endScale = 1.0f;
    i = 0;
    do {
        MMI_COPY_VEC_A3(&trail->position[i], src);
        i++;
        cond = (i < 0x20);
        /* DEBT(FAKE): Explicit nop reproduces the original copy loop timing before the branch. */
        __asm__ volatile("nop");
    } while (cond);
}

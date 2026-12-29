/* Shared 32-vector quadword init (124 B, 99 containers). */

#include "vu0.h"
#include "animated_trail.h"
#include "shared/math/vector_ops.h"

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void animated_trail_init(AnimatedTrail *trail, ShapeAnimation *data, float *src)
{
    int i;

    shape_player_init(&trail->animation, data);
    trail->endColor.packed = 0;
    trail->startColor.packed = 0x80808080U;
    trail->head = 0;
    trail->startScale = 1.0f;
    trail->endScale = 1.0f;
    for (i = 0; i < 32; i++) {
        copy_vec(&trail->position[i], src);
    }
}

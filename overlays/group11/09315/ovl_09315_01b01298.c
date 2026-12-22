#include "seeded_trail.h"

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void func_01B01298(SeededTrail *trail, ShapeAnimation *data)
{
    shape_player_init(&trail->animation, data);
    ResetSeededTrail(trail);
}

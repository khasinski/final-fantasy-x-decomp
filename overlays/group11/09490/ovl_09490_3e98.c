#include "trail_scene.h"

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void func_01B03E98(SeededTrail *trail, ShapeAnimation *data)
{
    shape_player_init(&trail->animation, data);
    ResetSeededTrail(trail);
}

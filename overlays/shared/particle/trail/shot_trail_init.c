#include "shared/battle/overdrive/shot_scene_resources.h"

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void seeded_trail_init(SeededTrail *trail, ShapeAnimation *data)
{
    shape_player_init(&trail->animation, data);
    ResetSeededTrail(trail);
}

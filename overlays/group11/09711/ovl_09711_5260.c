#include "common.h"

void scene_actors_place_in_circle(int actor, int count, int center, u16 startAngle, u16 yawOffset);

void scene_formation_place_circle(int actors, int count, int center, u16 start_angle, u16 yaw_offset)
{
    scene_actors_place_in_circle(actors, count, center, start_angle, yaw_offset);
}

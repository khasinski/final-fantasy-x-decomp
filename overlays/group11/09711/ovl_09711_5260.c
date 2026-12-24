#include "common.h"

void scene_actors_place_in_circle(int a0, int a1, int a2, u16 a3, u16 a4);

void scene_formation_place_circle(int actors, int count, int center, u16 start_angle, u16 yaw_offset)
{
    scene_actors_place_in_circle(actors, count, center, start_angle, yaw_offset);
}

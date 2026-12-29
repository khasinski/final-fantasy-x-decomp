#include "scene_objects.h"

void scene_actors_place_in_circle(SceneActor *actor, int count, float *center, u16 startAngle, u16 yawOffset, float radius);

void scene_formation_place_circle(SceneActor *actors, int count, float *center, u16 startAngle, u16 yawOffset, float radius)
{
    scene_actors_place_in_circle(actors, count, center, startAngle, yawOffset, radius);
}

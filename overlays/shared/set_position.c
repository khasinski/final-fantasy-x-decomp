#include "scene_objects.h"

void scene_actor_set_pos(SceneActor *p, float x, float y, float z)
{
    p->position.pos[0] = x;
    p->position.pos[1] = y;
    p->position.pos[2] = z;
    p->position.pos[3] = 1.0f;
}

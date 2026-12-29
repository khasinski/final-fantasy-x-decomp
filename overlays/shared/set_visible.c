#include "scene_objects.h"

int MsSetChrVisible(int, int);

void scene_actor_set_visible(SceneActor *p, int visible)
{
    if (p->id != 255) {
        MsSetChrVisible(p->id, visible);
    }
}

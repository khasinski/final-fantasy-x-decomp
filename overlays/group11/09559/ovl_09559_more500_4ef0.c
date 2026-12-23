#include "scene_objects.h"

int MsSetChrVisible(int);

void scene_actor_set_visible(SceneActor *p)
{
    if (p->id != 255) {
        MsSetChrVisible(p->id);
    }
}

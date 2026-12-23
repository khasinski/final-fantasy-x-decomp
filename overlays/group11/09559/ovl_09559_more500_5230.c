#include "scene_objects.h"

SceneActor *scene_actor_find_by_id(SceneActor *p, int n, int id)
{
    while (n--) {
        if (p->id == id) {
            return p;
        }
        p++;
    }
    return 0;
}

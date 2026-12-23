#include "scene_objects.h"

int MsEffectSetMotion(int, int);

void scene_actor_set_motion(SceneActor *p, int a)
{
    if (p->id != 255) {
        p->motion = a;
        p->counter = 0;
        p->motionResult = MsEffectSetMotion(p->id, a);
    }
}

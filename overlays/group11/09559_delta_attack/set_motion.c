#include "scene_objects.h"

int MsEffectSetMotion(int, int);

void scene_actor_set_motion(SceneActor *p, int a)
{
    if (p->id != 255) {
        p->motion = a;
        p->frame = 0;
        p->endFrame = MsEffectSetMotion(p->id, a);
    }
}

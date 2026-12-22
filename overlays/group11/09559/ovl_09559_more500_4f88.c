#include "scene_objects.h"

int MsEffectSetMotion(int, int);

void func_01B04F88(SceneActor *p, int a)
{
    if (p->id != 255) {
        p->motion = a;
        p->counter = 0;
        p->motionResult = MsEffectSetMotion(p->id, a);
    }
}

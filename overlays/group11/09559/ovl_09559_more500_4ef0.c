#include "scene_objects.h"

int MsSetChrVisible(int);

void func_01B04EF0(SceneActor *p)
{
    if (p->id != 255) {
        MsSetChrVisible(p->id);
    }
}

#include "scene_objects.h"

void Ch_DrawSetSituation(struct Chr *, int);

void func_01B051A8(SceneActor *p, int a)
{
    Ch_DrawSetSituation(p->handle, a);
}

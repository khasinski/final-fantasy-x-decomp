#include "scene_objects.h"

void Ch_DrawSetSituation(struct Chr *, int);

void scene_actor_set_draw_situation(SceneActor *p, int a)
{
    Ch_DrawSetSituation(p->handle, a);
}

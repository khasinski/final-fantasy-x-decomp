#include "attack_objects.h"

void passado_mindy_anim_start(Animation *w, EgoChr *source)
{
    ego_task_init(&w->task, passado_mindy_anim_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    w->source = source;
    w->state = 0;
}

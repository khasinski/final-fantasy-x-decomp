#include "attack_objects.h"

void passado_muzzle_aura_task(EgoTaskCall *call)
{
    AttachedEffect *s = call->context;
    EgoFloat4 color;

    switch (s->state) {
    case 0:
        break;
    case 20:
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 0.0f;
        ego_part_start_color_fade(&s->part, &color, 20);
        s->state++;
        /* fallthrough */
    case 21:
        if ((s->part.flags & 1) == 0) {
            ego_part_free(&s->part);
            ego_part_stop(&s->part);
            ego_task_unlink(call->task);
            s->state = 20000;
        }
        break;
    }
    s->timer--;
}

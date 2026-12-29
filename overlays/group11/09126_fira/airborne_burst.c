#include "shared/battle/resident_api.h"
#include "scene_globals.h"

void fira_single_task(EgoTaskCall *call)
{
    ModelLight *o = &g_bg_light;
    FiraScene *w = call->context;
    float t;

    t = w->elapsed + (1.0f / 30.0f);
    w->elapsed = t;
    switch (w->state) {
    case 0:
        if (t >= 0.25f) {
            MsSetDamage(g_caster_id, -5, 0);
            w->state++;
        }
        break;
    case 1:
        if (t >= 1.0f) {
            o->factors[3] = 1.0f;
            o->factors[2] = 1.0f;
            o->factors[1] = 1.0f;
            o->factors[0] = 1.0f;
            o->color[2] = 1.0f;
            o->color[1] = 1.0f;
            o->color[0] = 1.0f;

            ego_bg_val_start_fade_with_threshold(o, 0, 0.05f, 1.0f);
            ego_task_unlink(call->task);
        }
        break;
    }
}

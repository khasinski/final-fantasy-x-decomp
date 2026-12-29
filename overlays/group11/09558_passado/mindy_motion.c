#include "attack_objects.h"
#include "shared/battle/resident_api.h"

extern void MsEffectEndMotion(s32, s32);

void passado_mindy_anim_task(EgoTaskCall *call)
{
    Animation *w = call->context;
    EgoChr *source = w->source;

    for (;;) {
        switch (w->state) {
        case 0:
            MsEffectSetMotion(source->id, 184);
            w->state++;
            break;
        case 1:
            if (MsEffectCheckMotion(source->id) != 0) {
                MsEffectSetMotion(source->id, 185);
                w->state++;
            }
            break;
        case 10:
            MsEffectSetMotion(source->id, 186);
            w->timer = 96;
            w->state++;
            break;
        case 11:
            if (w->timer <= 0) {
                w->state = 20;
                continue;
            }
            break;
        case 20:
            MsEffectSetMotion(source->id, 187);
            w->state++;
            break;
        case 21:
            if (MsEffectCheckMotion(source->id) != 0) {
                MsEffectEndMotion(source->id, 0);
                ego_task_unlink(call->task);
                w->state = 20000;
            }
            break;
        }
        w->timer--;
        break;
    }
}

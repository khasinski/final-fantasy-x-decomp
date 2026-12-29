#include "attack_objects.h"
#include "shared/battle/resident_api.h"
#include "scene_resources.h"

extern void MsEffectEndMotion(s32 chr, s32 motion);

void razzia_sandy_anim_task(EgoTaskCall *call)
{
    RazziaMotion *o = call->context;
    EgoChr *character = o->character;
    EgoFloat4 color; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

    switch (o->state) {
    case 0:
        MsEffectSetMotion(character->id, 0xB8);
        o->state++;
        break;
    case 1:
        if (MsEffectCheckMotion(character->id) != 0) {
            MsEffectSetMotion(character->id, 0xB9);
            o->state++;
        }
        break;
    case 2:
        break;
    case 10000:
        MsEffectSetMotion(character->id, 0xBA);
        o->timer = 0x40;
        o->state++;
        break;
    case 10001:
        if (o->timer <= 0) {
            ego_vec_init(&o->position, &g_scene_root);
            ego_chr_get_pos(o->character, &o->position.v);
            o->position.v.w = 1.0f;
            ego_se_init(&o->sound, &g_scene_root, &g_root_mat, &o->position, g_effect_oef2, 2);
            ego_se_start(&o->sound, 0);
            o->state++;
        }
        break;
    case 10002:
        if (MsEffectCheckMotion(character->id) != 0) {
            MsEffectEndMotion(character->id, 0);
            ego_task_unlink(call->task);
            o->state = 20000;
        }
        break;
    }

    o->timer--;
}

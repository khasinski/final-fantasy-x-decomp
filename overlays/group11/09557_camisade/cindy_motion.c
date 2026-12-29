#include "attack_objects.h"
#include "shared/battle/resident_api.h"

extern void MsEffectEndMotion(s32, s32);

void camisade_cindy_anim_task(EgoTaskCall *call)
{
    EgoFloat4 rest;
    CasterMotion *motion = call->context;
    EgoChr *caster = motion->caster;

    switch (motion->state) {
    case 0:
        MsEffectSetMotion(caster->id, 184);
        motion->state++;
        break;
    case 1:
        if (MsEffectCheckMotion(caster->id) != 0) {
            MsEffectSetMotion(caster->id, 185);
            motion->state++;
        }
        break;
    case 2:
        break;
    case 10:
        MsEffectSetMotion(caster->id, 186);
        motion->state++;
        break;
    case 11:
        if (MsEffectCheckMotion(caster->id) != 0) {
            MsEffectSetMotion(caster->id, 187);
            motion->state++;
        }
        break;
    case 12:
        break;
    case 30:
        MsEffectSetMotion(caster->id, 188);
        motion->state++;
        break;
    case 31:
        if (MsEffectCheckMotion(caster->id) != 0) {
            MsEffectSetMotion(caster->id, 189);
            motion->state++;
        }
        break;
    case 32:
        break;
    case 10000:
        MsEffectSetMotion(caster->id, 181);
        motion->state++;
        break;
    case 10001:
        if (MsEffectCheckMotion(caster->id) != 0) {
            float frames = MsEffectSetMotion(caster->id, 182);
            motion->frames = frames;
            motion->totalFrames = frames;
            sceVu0SubVector(&motion->way, &motion->position->v, &motion->start);
            motion->state++;
        }
        break;
    case 10002:
        motion->frames -= 1.0f;
        sceVu0ScaleVector(&rest, &motion->way, motion->frames / motion->totalFrames);
        sceVu0AddVector(&motion->position->v, &motion->start, &rest);
        if (MsEffectCheckMotion(caster->id) != 0) {
            MsEffectSetMotion(caster->id, 183);
            motion->state++;
        }
        break;
    case 10003:
        if (MsEffectCheckMotion(caster->id) != 0) {
            MsEffectEndMotion(caster->id, 0);
            ego_chr_clear_org_mtx(caster);
            ego_task_unlink(call->task);
            motion->state = 20000;
        }
        break;
    }
    motion->timer--;
}

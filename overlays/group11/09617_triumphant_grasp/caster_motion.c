#include "grasp_work.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern s32 g_caster_motion_ids[][5];

static inline void triumphant_grasp_caster_motion_step(EgoTaskCall *call, GraspCasterMotion *o) {
    switch (o->state) {
        case 0:
            MsEffectSetMotion(o->caster->id, g_caster_motion_ids[o->motionSet][0]);
            o->state++;
            break;
        case 1:
            if (MsEffectCheckMotion(o->caster->id) != 0) {
                MsEffectSetMotion(o->caster->id, g_caster_motion_ids[o->motionSet][1]);
                o->timer = 69;
                o->state++;
            }
            break;
        case 2:
            if (o->timer <= 0) {
                o->state = 10;
                triumphant_grasp_caster_motion_step(call, o);
                return;
            }
            break;
        case 10:
            MsEffectSetMotion(o->caster->id, g_caster_motion_ids[o->motionSet][2]);
            o->state++;
            break;
        case 11:
            if (MsEffectCheckMotion(o->caster->id) != 0) {
                MsEffectSetMotion(o->caster->id, g_caster_motion_ids[o->motionSet][3]);
                o->timer = 30;
                o->state++;
            }
            break;
        case 12:
            if (o->timer <= 0) {
                o->state = 10000;
                triumphant_grasp_caster_motion_step(call, o);
                return;
            }
            break;
        case 10000:
            MsEffectSetMotion(o->caster->id, g_caster_motion_ids[o->motionSet][4]);
            o->state++;
            break;
        case 10001:
            if (MsEffectCheckMotion(o->caster->id) != 0) {
                ego_chr_clear_org_mtx(o->caster);
                MsEffectEndMotion(o->caster->id, 0);
                ego_task_unlink(call->task);
                o->state = 20000;
            }
            break;
    }

    if (o->frame++ >= 40) {
        if (o->position.v.y > o->ground) {
            o->position.v.y -= 0.15f;
            if (o->position.v.y <= o->ground) {
                o->position.v.y = o->ground;
            }
        }
    }
    o->timer--;
}

void triumphant_grasp_caster_motion_task(EgoTaskCall *call) {
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

    triumphant_grasp_caster_motion_step(call, call->context);
}

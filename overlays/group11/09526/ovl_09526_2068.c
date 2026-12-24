#include "jecht_beam.h"
#include "ovl_resident.h"

extern int g_caster_id;

extern int MsGetMotionNum(int);

void jecht_beam_motion_task(EgoTaskCall *call)
{
    BeamMotion *motion = call->context;

retry:
    switch (motion->state) {
    case 0:
        motion->timer = 10;
        motion->state++;
    case 1:
        if (motion->timer <= 0) {
            motion->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        if (MsGetMotionNum(g_caster_id) == 0x79) {
            MsEffectSetMotion(g_caster_id, 0x7A);
        } else {
            MsEffectSetMotion(g_caster_id, 0x8A);
        }
        motion->state++;
        break;
    case 11:
        if (MsEffectCheckMotion(g_caster_id)) {
            ego_task_unlink(call->task);
            motion->state = 20000;
        }
        break;
    }
    motion->timer--;
}

#include "razzia.h"
#include "ovl_resident.h"
#include "externs.h"

extern int D_01B00508;
extern u8 D_01B00518;

void razzia_target_hit_task(EgoTaskCall *call)
{
    RazziaTargetHit *o = call->context;
    EgoFloat4 color;

retry:
    switch (o->state) {
    case 0:
        o->timer = 35;
        o->state++;
        break;
    case 1:
        if (o->timer <= 0) {
            ego_se_init(&o->sound, &D_01B008E8, &D_01B006C0, &o->position, D_01B00500, 1);
            ego_se_start(&o->sound, 0);

            if (o->targetFlying != 0) {
                ego_part_init(&o->hit, &D_01B00908, &o->transform, D_01B11CDC, &D_01B11CB0, 2);
                ego_part_init(&o->groundHit, &D_01B00908, &o->groundTransform, D_01B11CDC, &D_01B11CB0, 7);

                color.w = 1.0f - (o->position.v.y - o->groundPosition.v.y) / -65.0f;
                if (color.w < 0.0f) {
                    color.w = 0.0f;
                }
                o->groundHit.particle.scale[3] = color.w * 4096.0f;
            } else {
                ego_part_init(&o->hit, &D_01B00908, &o->transform, D_01B11CDC, &D_01B11CB0, 1);
            }
            MsSetDamage(D_01B00508, D_01B00518, 0);
            o->state++;
        }
        break;
    case 2:
        if ((o->hit.flags & 4) && (o->targetFlying == 0 || (o->groundHit.flags & 4))) {
            o->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        o->state = 20000;
        break;
    }

    o->timer--;
}

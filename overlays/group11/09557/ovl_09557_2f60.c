#include "camisade.h"
#include "ovl_resident.h"

void camisade_charge_burst_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    Burst *burst = call->context;

loop:
    switch (burst->state) {
    case 0:
        burst->timer = 38;
        burst->state++;
        /* fallthrough */
    case 1:
        if (burst->timer > 0) {
            break;
        }
        screen_shake_start(&D_01B00A68, 0.0f, 0.0f, 1.0f, 3.0f, 1.0f, 0.0f, 15.0f, 0);
        ego_part_init(&burst->part, &D_01B00A48, &burst->mat, D_01B1055C, &D_01B10530, 3);
        TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00640, 5, 0));
        burst->state++;
        break;
    case 2:
        if (burst->part.flags & 4) {
            burst->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        burst->state = 20000;
        break;
    }
    burst->timer--;
}

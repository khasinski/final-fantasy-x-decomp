#include "shared/battle/attack/leaping_swing_scene.h"
#include "shared/ego/task_and_control_init.h"
#include "scene_roots.h"


void leaping_swing_delay_task(EgoTaskCall *arg)
{
    LeapingSwingDelayWork *ctx = (LeapingSwingDelayWork *)arg->context;

    switch (ctx->state) {
    case 0:
        ctx->timer = 0x5A;
        ctx->state += 1;
        break;
    case 1:
        if (ctx->timer > 0) {
            break;
        }
        ctx->state = 10000;
        leaping_swing_delay_task(arg);
        return;
    case 10000:
        ego_task_unlink(arg->task);
        break;
    }
    ctx->timer -= 1;
}

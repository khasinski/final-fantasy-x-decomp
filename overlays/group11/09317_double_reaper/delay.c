#include "scene.h"
#include "shared/ego/task_and_control_init.h"


void double_reaper_delay_unlink_task(EgoTaskCall *arg)
{
    DoubleReaperDelayWork *ctx = (DoubleReaperDelayWork *)arg->context;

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
        double_reaper_delay_unlink_task(arg);
        return;
    case 10000:
        ego_task_unlink(arg->task);
        break;
    }
    ctx->timer -= 1;
}

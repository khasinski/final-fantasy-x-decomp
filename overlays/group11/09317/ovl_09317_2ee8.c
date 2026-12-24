#include "scene.h"

extern void EgoListItm_unlink(EgoListItm **);

void double_reaper_delay_unlink_task(EgoTaskCall *arg)
{
    DoubleReaperDelayWork *ctx = (DoubleReaperDelayWork *)arg->context;
    EgoListItm *m_end;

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
        m_end = &arg->task->link;
        EgoListItm_unlink(&m_end);
        break;
    }
    ctx->timer -= 1;
}

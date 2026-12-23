#include "ego.h"

typedef struct {
    EgoTask task;
    unsigned int state;
    u8 pad1C[0x20];
    int timer;
} Ovl9316Ctx;

extern void EgoListItm_unlink(EgoListItm **);

void leaping_swing_delay_task(EgoTaskCall *arg)
{
    Ovl9316Ctx *ctx = (Ovl9316Ctx *)arg->context;
    EgoListItm *m_end;

top:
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
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        m_end = &arg->task->link;
        EgoListItm_unlink(&m_end);
        break;
    }
    ctx->timer -= 1;
}

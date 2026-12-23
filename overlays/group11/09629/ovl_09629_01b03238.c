#include "common.h"
#include "ovl_resident.h"

typedef struct Task3238 {
    u8 pad00[0x18];       /* 0x00 */
    u32 state;            /* 0x18 */
    u8 pad1C[0x18];       /* 0x1C */
    s32 timer;            /* 0x34 */
} Task3238;

typedef struct Ctx3238 {
    void *p00;
    Task3238 *task;
} Ctx3238;

extern void EgoListItm_unlink(void *);

void draws_sword_aura_fp_task(Ctx3238 *ctx)
{
    Task3238 *t = ctx->task;

retry:
    switch (t->state) {
    case 0:
        t->timer = 20;
        t->state++;
    case 1:
        if (t->timer <= 0) {
            t->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        pppFpIDon(21);
        pppFpIDon(22);
        {
            void *msg[1];
            msg[0] = ctx->p00;
            EgoListItm_unlink(msg);
        }
        t->state = 20000;
        break;
    }
    t->timer--;
}

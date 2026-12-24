#include "common.h"
#include "ovl_resident.h"

typedef struct TblEntry0620 {
    u16 h00;
    u16 pad02;
    u16 h04;
    u16 pad06;
} TblEntry0620;

typedef struct Task3100 {
    u8 pad00[0x18];       /* 0x00 */
    u32 state;            /* 0x18 */
    u8 pad1C[0x18];       /* 0x1C */
    s32 timer;            /* 0x34 */
    u8 pad38[0x04];       /* 0x38 */
    s32 idx;              /* 0x3C */
} Task3100;

typedef struct Ctx3100 {
    void *p00;
    Task3100 *task;
} Ctx3100;

extern TblEntry0620 g_fp_id_pairs[];
extern void EgoListItm_unlink(void *);

void draws_sword_fp_enable_task(Ctx3100 *ctx)
{
    Task3100 *t = ctx->task;

retry:
    switch (t->state) {
    case 0:
        t->timer = 119;
        t->state++;
    case 1:
        if (t->timer <= 0) {
            t->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        pppFpIDon(g_fp_id_pairs[t->idx].h04);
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

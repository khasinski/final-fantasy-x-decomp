#include "p6_overlay.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int timer;
    int w20;
    float f24;
    float f28;
    EgoStdMat *p2C;
} State3FF8;

typedef struct {
    u32 w00;
    State3FF8 *st;
} Ctx3FF8;


void ego_rise_and_drift_task(Ctx3FF8 *a0)
{
    State3FF8 *st = a0->st;
    u32 arg0;
    u32 arg1;

top:
    switch (st->state) {
    case 0:
        st->state = 20;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 20:
        st->timer = 0x3C;
        st->f24 = 7.0f;
        st->state = 21;
    case 21:
        st->f24 *= 0.8f;
        st->p2C->n0->v.y += st->f24;
        if (st->timer > 0) {
            break;
        }
        st->state = 10;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10:
        st->w20 = 0;
        st->state = 11;
        st->f24 = 0.0f;
        st->f28 = 0.0f;
    case 11:
        st->f24 += 0.006f;
        st->f28 += 0.003f;
        st->w20 += 2;
        st->p2C->n0->v.x -= st->f24;
        st->p2C->n1->v.y += st->w20;
        st->p2C->n0->v.y -= st->f28;
        st->p2C->n0->v.z += st->f24;
        if (st->w20 >= 0x80) {
            st->timer = 0x50;
            st->state++;
        }
        break;
    case 12:
        st->p2C->n0->v.x -= st->f24;
        st->p2C->n1->v.y += st->w20;
        st->p2C->n0->v.y -= st->f28;
        st->p2C->n0->v.z += st->f24;
        if (st->timer <= 0) {
            st->timer = 0xF0;
            st->state++;
        }
        break;
    case 13:
        st->w20 -= 4;
        st->p2C->n1->v.y += st->w20;
        if (st->w20 <= 0) {
            st->state++;
        }
    case 14:
        st->p2C->n0->v.x -= st->f24;
        st->p2C->n0->v.y -= st->f28;
        st->p2C->n0->v.z += st->f24;
        break;
    case 10000:
        arg0 = a0->w00;
        EgoListItm_unlink(&arg0);
        arg1 = a0->w00;
        func_01B0E6E8(&arg1);
        st->state = 20000;
        break;
    }
    st->timer--;
}

#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x18 (24) */
    void *p1C;          /* 0x1C (28) */
    u8 pad20[0x0C];
    s32 w2C;            /* 0x2C (44) */
    s32 w30;            /* 0x30 (48) */
} ObjC458;

typedef struct {
    void *p00;
    ObjC458 *obj;
} CtxC458;

typedef struct {
    void *p00;
    s32 val;
} MsgC458;

extern void EgoChr_check_motion_thunk(void *msg);
extern void EgoChr_play_motion_thunk(void *msg);
extern void EgoListItm_unlink(void *msg);

void thors_hammer_caster_task(CtxC458 *ctx)
{
    MsgC458 m0;               /* sp+0x00 */
    MsgC458 m1;               /* sp+0x10 */
    MsgC458 m2;               /* sp+0x20 */
    MsgC458 m3;               /* sp+0x30 */
    MsgC458 m4;               /* sp+0x40 */
    void *m5;                 /* sp+0x50 */
    ObjC458 *o = ctx->obj;

retry:
    switch (o->state) {
        case 0:
        case 1:
            break;
        case 10:
            o->state = 11;
            break;
        case 11:
            m0.p00 = o->p1C;
            EgoChr_check_motion_thunk(&m0);
            if (m0.val != 0) {
                o->state = 20;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 20: {
            MsgC458 *p = &m1;
            m1.p00 = o->p1C;
            p->val = 185;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 21:
            break;
        case 30: {
            MsgC458 *p = &m1;
            m1.p00 = o->p1C;
            p->val = 186;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 31:
            m1.p00 = o->p1C;
            EgoChr_check_motion_thunk(&m1);
            if (m1.val != 0) {
                o->state = 40;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 40: {
            MsgC458 *p = &m2;
            m2.p00 = o->p1C;
            p->val = 187;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 41:
            break;
        case 50: {
            MsgC458 *p = &m2;
            m2.p00 = o->p1C;
            p->val = 190;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 51:
            m2.p00 = o->p1C;
            EgoChr_check_motion_thunk(&m2);
            if (m2.val != 0) {
                MsgC458 *p = &m3;
                m3.p00 = o->p1C;
                p->val = 188;
                EgoChr_play_motion_thunk(p);
                o->state++;
            }
            break;
        case 52:
            break;
        case 60: {
            MsgC458 *p = &m3;
            m3.p00 = o->p1C;
            p->val = 189;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 61:
            m3.p00 = o->p1C;
            EgoChr_check_motion_thunk(&m3);
            if (m3.val != 0) {
                MsgC458 *p = &m4;
                m4.p00 = o->p1C;
                p->val = 188;
                EgoChr_play_motion_thunk(p);
                o->w30 = 0;
                o->state++;
            }
            break;
        case 62:
            break;
        case 10000:
            m5 = ctx->p00;
            EgoListItm_unlink(&m5);
            break;
    }

    o->w2C++;
    o->w30++;
}

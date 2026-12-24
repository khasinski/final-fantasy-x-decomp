#include "ego_init.h"

typedef struct {
    EgoTask task;
    u32 state;          /* 0x18 (24) */
    EgoChr *chr;        /* 0x1C (28) */
    u8 pad20[0x0C];
    s32 totalFrames;    /* 0x2C (44) */
    s32 stateFrames;    /* 0x30 (48) */
} ThorsHammerCasterWork;

typedef struct {
    EgoChr *chr;
    s32 val;
} EgoChrMotionMsg;

extern void EgoChr_check_motion_thunk(void *msg);
extern void EgoChr_play_motion_thunk(void *msg);

void thors_hammer_caster_task(EgoTaskCall *ctx)
{
    EgoChrMotionMsg m0;       /* sp+0x00 */
    EgoChrMotionMsg m1;       /* sp+0x10 */
    EgoChrMotionMsg m2;       /* sp+0x20 */
    EgoChrMotionMsg m3;       /* sp+0x30 */
    EgoChrMotionMsg m4;       /* sp+0x40 */
    EgoTask *m5;              /* sp+0x50 */
    ThorsHammerCasterWork *o = (ThorsHammerCasterWork *)ctx->context;

retry:
    switch (o->state) {
        case 0:
        case 1:
            break;
        case 10:
            o->state = 11;
            break;
        case 11:
            m0.chr = o->chr;
            EgoChr_check_motion_thunk(&m0);
            if (m0.val != 0) {
                o->state = 20;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 20: {
            EgoChrMotionMsg *p = &m1;
            m1.chr = o->chr;
            p->val = 185;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 21:
            break;
        case 30: {
            EgoChrMotionMsg *p = &m1;
            m1.chr = o->chr;
            p->val = 186;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 31:
            m1.chr = o->chr;
            EgoChr_check_motion_thunk(&m1);
            if (m1.val != 0) {
                o->state = 40;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 40: {
            EgoChrMotionMsg *p = &m2;
            m2.chr = o->chr;
            p->val = 187;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 41:
            break;
        case 50: {
            EgoChrMotionMsg *p = &m2;
            m2.chr = o->chr;
            p->val = 190;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 51:
            m2.chr = o->chr;
            EgoChr_check_motion_thunk(&m2);
            if (m2.val != 0) {
                EgoChrMotionMsg *p = &m3;
                m3.chr = o->chr;
                p->val = 188;
                EgoChr_play_motion_thunk(p);
                o->state++;
            }
            break;
        case 52:
            break;
        case 60: {
            EgoChrMotionMsg *p = &m3;
            m3.chr = o->chr;
            p->val = 189;
            EgoChr_play_motion_thunk(p);
            o->state++;
            break;
        }
        case 61:
            m3.chr = o->chr;
            EgoChr_check_motion_thunk(&m3);
            if (m3.val != 0) {
                EgoChrMotionMsg *p = &m4;
                m4.chr = o->chr;
                p->val = 188;
                EgoChr_play_motion_thunk(p);
                o->stateFrames = 0;
                o->state++;
            }
            break;
        case 62:
            break;
        case 10000:
            m5 = ctx->task;
            EgoListItm_unlink(&m5);
            break;
    }

    o->totalFrames++;
    o->stateFrames++;
}

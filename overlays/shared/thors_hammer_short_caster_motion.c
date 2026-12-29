#include "thors_hammer_short_scene_work.h"

extern void EgoChr_check_motion_thunk(void *);

/* Arguments of the calls for the motion of a character. */
typedef struct {
    EgoChr *chr;
    int motion;                 /* EgoChr_check_motion returns here whether the motion is over */
    int unused[2];
} MotionCall;

void thors_hammer_short_caster_task(EgoTaskCall *call)
{
    ShortCaster *work = call->context;
    MotionCall msg0;
    MotionCall msg1;
    MotionCall msg2;
    MotionCall msg3;

loop:
    switch (work->state) {
    case 0:
    case 1:
        break;
    case 10:
        msg0.chr = work->chr;
        msg0.motion = 0xB8;
        EgoChr_play_motion_thunk(&msg0);
        work->state++;
        break;
    case 11:
        msg0.chr = work->chr;
        EgoChr_check_motion_thunk(&msg0);
        if (msg0.motion != 0) {
            work->state = 20;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 20: {
        MotionCall *p = &msg1;
        p->chr = work->chr;
        p->motion = 0xB9;
        EgoChr_play_motion_thunk(p);
        work->state++;
        break;
    }
    case 21:
        break;
    case 30: {
        MotionCall *p = &msg1;
        p->chr = work->chr;
        p->motion = 0xBA;
        EgoChr_play_motion_thunk(p);
        work->state++;
        break;
    }
    case 31:
        msg1.chr = work->chr;
        EgoChr_check_motion_thunk(&msg1);
        if (msg1.motion != 0) {
            work->state = 40;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 40: {
        MotionCall *p = &msg2;
        p->chr = work->chr;
        p->motion = 0xBB;
        EgoChr_play_motion_thunk(p);
        work->state++;
        break;
    }
    case 41:
        break;
    case 50:
        work->state = 51;
        break;
    case 51:
        break;
    case 60: {
        MotionCall *p = &msg2;
        p->chr = work->chr;
        p->motion = 0xBD;
        EgoChr_play_motion_thunk(p);
        work->state++;
        break;
    }
    case 61:
        msg2.chr = work->chr;
        EgoChr_check_motion_thunk(&msg2);
        if (msg2.motion != 0) {
            MotionCall *p = &msg3;
            p->chr = work->chr;
            p->motion = 0xBC;
            EgoChr_play_motion_thunk(p);
            work->state++;
        }
        break;
    case 62:
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }

    work->stateFrames++;
    work->frames++;
}

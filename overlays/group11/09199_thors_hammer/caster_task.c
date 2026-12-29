#include "shared/ego/camera/camera_scene.h"

extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoListItm_unlink(void *);

void ixion_thors_hammer_caster_task(EgoTaskCall *call)
{
    IxionActor *work = call->context;
    IxionMotion initial;
    IxionMotion first;
    IxionMotion second;
    IxionMotion third;
    IxionMotion last;
    EgoTask *task;

loop:
    switch (work->state) {
    case 0:
        break;
    case 1:
        break;
    case 10:
        work->state = 11;
        break;
    case 11:
        initial.chr = work->subject;
        EgoChr_check_motion_thunk(&initial);
        if (initial.motion != 0) {
            work->state = 20;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 20:
        {
            IxionMotion *p = &first;
            first.chr = work->subject;
            p->motion = 0xB9;
            EgoChr_play_motion_thunk(p);
        }
        work->state++;
        break;
    case 21:
        break;
    case 30:
        {
            IxionMotion *p = &first;
            first.chr = work->subject;
            p->motion = 0xBA;
            EgoChr_play_motion_thunk(p);
        }
        work->state++;
        break;
    case 31:
        first.chr = work->subject;
        EgoChr_check_motion_thunk(&first);
        if (first.motion != 0) {
            work->state = 40;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 40:
        {
            IxionMotion *p = &second;
            second.chr = work->subject;
            p->motion = 0xBB;
            EgoChr_play_motion_thunk(p);
        }
        work->state++;
        break;
    case 41:
        break;
    case 50:
        {
            IxionMotion *p = &second;
            second.chr = work->subject;
            p->motion = 0xBE;
            EgoChr_play_motion_thunk(p);
        }
        work->state++;
        break;
    case 51:
        second.chr = work->subject;
        EgoChr_check_motion_thunk(&second);
        if (second.motion != 0) {
            IxionMotion *p = &third;
            third.chr = work->subject;
            p->motion = 0xBC;
            EgoChr_play_motion_thunk(p);
            work->state++;
        }
        break;
    case 52:
        break;
    case 60:
        {
            IxionMotion *p = &third;
            third.chr = work->subject;
            p->motion = 0xBD;
            EgoChr_play_motion_thunk(p);
        }
        work->state++;
        break;
    case 61:
        third.chr = work->subject;
        EgoChr_check_motion_thunk(&third);
        if (third.motion != 0) {
            IxionMotion *p = &last;
            last.chr = work->subject;
            p->motion = 0xBC;
            EgoChr_play_motion_thunk(p);
            work->state++;
        }
        break;
    case 62:
        break;
    case 10000:
        task = call->task;
        EgoListItm_unlink(&task);
        break;
    }

    work->stateFrames++;
    work->frames++;
}

#include "motion_sequence.h"
/* Shared 09053-family helper (TU rank 13, 215 containers): motion script step. */
#include "shared/particle/effect_particle_api.h"

extern int g_targets_effect_id; /* Packed battle character id and kind. */
extern int MsEffectCheckMotion(int);
extern int Ch_GetWaitMotion(void *);
extern void effect_motion_seq_set_speed(P8Motion *, int);
extern void Ch_MotionSetNextHokan(void *, int);
extern void effect_target_cloth_reset(int);
extern void MsEffectPlayEndMotion(int arg);
extern int MsEffectSetMotion(int id, int b);
extern void Ch_ResetMotion(void *);
extern void Ch_SetSequence(void *, int);
extern void Ch_SetSysMotion(void *, int, int);
extern int Ch_GetSeqFrame(void *);
extern void effect_motion_seq_end(P8Motion *, int);

int effect_motion_seq_update(P8Motion *motion)
{
    int ready;
    const P8MotCmd *c;
    int wait_val;

    if (motion->done == 1) {
        return 1;
    }
    if (motion->wait == 0) {
        motion->timer++;
        if (motion->kind == 0) {
            ready = MsEffectCheckMotion(motion->slot);
        } else {
            int r = 1;
            if (Ch_GetWaitMotion((void *)motion->handle) != 0) {
                r = 0;
            }
            ready = r;
        }
    } else {
        motion->wait--;
        ready = (motion->wait == 0);
    }
    if (!ready) {
        return motion->done;
    }
    for (;;) {
        c = &motion->cmds[++motion->pc];
        switch (c->cmd) {
        case -2:
            effect_motion_seq_set_speed(motion, c->arg);
            continue;
        case -3:
            Ch_MotionSetNextHokan((void *)motion->handle, 0);
            continue;
        case -4:
            effect_target_cloth_reset(motion->id);
            continue;
#ifndef FFX_EFFECT_JP
        case -5:
            MsEffectPlayEndMotion(g_targets_effect_id);
            wait_val = 1;
            break;
#endif
        case -1:
            wait_val = 1;
            break;
        default:
            switch (motion->kind) {
            case 0:
                wait_val = MsEffectSetMotion(motion->slot, c->cmd);
                break;
            case 1:
                Ch_ResetMotion((void *)motion->handle);
                Ch_SetSequence((void *)motion->handle, c->cmd);
                wait_val = Ch_GetSeqFrame((void *)motion->handle);
                break;
            case 2:
                Ch_ResetMotion((void *)motion->handle);
                Ch_SetSysMotion((void *)motion->handle, 1, c->cmd);
                wait_val = Ch_GetSeqFrame((void *)motion->handle);
                break;
            default:
                wait_val = 1;
                break;
            }
            break;
        }
        switch (c->arg) {
        case -1:
            effect_motion_seq_end(motion, 0);
            break;
        case -2:
            motion->wait = 0;
            motion->timer = 0;
            break;
        case -3:
            effect_motion_seq_end(motion, 1);
            break;
        case -4:
            motion->done = 1;
            break;
        case -5:
            effect_motion_seq_end(motion, 3);
            break;
        case -6:
            effect_motion_seq_end(motion, 2);
            break;
        case -7:
            if (wait_val <= 0) {
                if (motion->kind == 0) {
                    wait_val = MsEffectSetMotion(motion->slot, 0x10);
                    if (wait_val <= 0) {
                        wait_val = 1;
                    }
                } else {
                    wait_val = 1;
                }
            }
            motion->wait = wait_val;
            motion->pc--;
            break;
        default:
            motion->wait = c->arg;
            break;
        }
        return motion->done;
    }
}

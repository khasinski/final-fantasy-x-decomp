#include "shared/motion/motion_sequence.h"

#include "shared/battle/resident_api.h"
extern signed char Ch_GetWaitMotion(void *);
extern void Ch_MotionSetNextHokan(void *, s32);
extern void Ch_ResetMotion(void *);
extern int Ch_SetSequence(void *, u32);
extern void Ch_SetSysMotion(void *chr, int grp, int idx);
extern s32 Ch_GetSeqFrame(void *);
extern void effect_target_cloth_reset_with_norm(int);
extern void effect_motion_seq_set_speed(P8Motion *, s32);
extern void effect_motion_seq_end(P8Motion *, s32);

s32 effect_motion_seq_update_gated(P8Motion *seq) {
    const P8MotCmd *entry;
    s32 frames;
    s32 ready;

    if (seq->done == 1) {
        return 1;
    }
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }

    if (seq->wait == 0) {
        seq->timer++;
        if (seq->kind == 0) {
            ready = MsEffectCheckMotion(seq->slot);
        } else {
            s32 ok = 1;
            if (Ch_GetWaitMotion((void *)seq->handle) != 0) {
                ok = 0;
            }
            ready = ok;
        }
    } else {
        seq->wait--;
        ready = seq->wait == 0;
    }

    if (ready) {
        while (1) {
            seq->pc++;
            entry = &seq->cmds[seq->pc];
            switch (entry->cmd) {
            case -2:
                effect_motion_seq_set_speed(seq, entry->arg);
                continue;
            case -3:
                Ch_MotionSetNextHokan((void *)seq->handle, 0);
                continue;
            case -4:
                effect_target_cloth_reset_with_norm(seq->id);
                continue;
            case -1:
                frames = 1;
                break;
            default:
                switch (seq->kind) {
                case 0:
                    frames = MsEffectSetMotion(seq->slot, entry->cmd);
                    break;
                case 1:
                    Ch_ResetMotion((void *)seq->handle);
                    Ch_SetSequence((void *)seq->handle, entry->cmd);
                    frames = Ch_GetSeqFrame((void *)seq->handle);
                    break;
                case 2:
                    Ch_ResetMotion((void *)seq->handle);
                    Ch_SetSysMotion((void *)seq->handle, 1, entry->cmd);
                    frames = Ch_GetSeqFrame((void *)seq->handle);
                    break;
                default:
                    frames = 1;
                    break;
                }
                break;
            }
            break;
        }

        switch (entry->arg) {
        case -1:
            effect_motion_seq_end(seq, 0);
            break;
        case -2:
            seq->wait = 0;
            seq->timer = 0;
            break;
        case -3:
            effect_motion_seq_end(seq, 1);
            break;
        case -4:
            seq->done = 1;
            break;
        case -5:
            effect_motion_seq_end(seq, 3);
            break;
        case -6:
            effect_motion_seq_end(seq, 2);
            break;
        case -7:
            if (frames <= 0) {
                s32 mode = seq->kind;
                if (mode == 0) {
                    frames = MsEffectSetMotion(seq->slot, 0x10);
                    if (frames <= mode) {
                        frames = 1;
                    }
                } else {
                    frames = 1;
                }
            }
            seq->wait = frames;
            seq->pc--;
            break;
        default:
            seq->wait = entry->arg;
            break;
        }
    }

    return seq->done;
}

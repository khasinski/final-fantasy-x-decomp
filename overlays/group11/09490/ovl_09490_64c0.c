#include "common.h"

#include "ovl_resident.h"
typedef struct {
    s32 cmd;
    s32 arg;
} MotionEntry;

typedef struct {
    MotionEntry *entries;
    void *unk04;
    int unk08;
    void *unk0C;
    s32 idx;
    s32 done;
    s16 timer;
    s16 unk1A;
    s16 mode;
} MotionCtrl;

extern signed char Ch_GetWaitMotion(void *);
extern void Ch_MotionSetNextHokan(void *, s32);
extern void Ch_ResetMotion(void *);
extern int Ch_SetSequence(void *, s32);
extern void Ch_SetSysMotion(void *chr, int grp, int idx);
extern s32 Ch_GetSeqFrame(void *);
extern void effect_target_cloth_reset_with_norm(void *);
extern void effect_motion_seq_set_speed(MotionCtrl *, s32);
extern void effect_motion_seq_end(MotionCtrl *, s32);

s32 effect_motion_seq_update_gated(MotionCtrl *ctrl) {
    MotionEntry *entry;
    s32 frames;
    s32 ready;

    if (ctrl->done == 1) {
        return 1;
    }
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }

    if (ctrl->timer == 0) {
        ctrl->unk1A++;
        if (ctrl->mode == 0) {
            ready = MsEffectCheckMotion(ctrl->unk08);
        } else {
            s32 ok = 1;
            if (Ch_GetWaitMotion(ctrl->unk0C) != 0) {
                ok = 0;
            }
            ready = ok;
        }
    } else {
        ctrl->timer--;
        ready = ctrl->timer == 0;
    }

    if (ready) {
        while (1) {
            ctrl->idx++;
            entry = &ctrl->entries[ctrl->idx];
            switch (entry->cmd) {
            case -2:
                effect_motion_seq_set_speed(ctrl, entry->arg);
                continue;
            case -3:
                Ch_MotionSetNextHokan(ctrl->unk0C, 0);
                continue;
            case -4:
                effect_target_cloth_reset_with_norm(ctrl->unk04);
                continue;
            case -1:
                frames = 1;
                break;
            default:
                switch (ctrl->mode) {
                case 0:
                    frames = MsEffectSetMotion(ctrl->unk08, entry->cmd);
                    break;
                case 1:
                    Ch_ResetMotion(ctrl->unk0C);
                    Ch_SetSequence(ctrl->unk0C, entry->cmd);
                    frames = Ch_GetSeqFrame(ctrl->unk0C);
                    break;
                case 2:
                    Ch_ResetMotion(ctrl->unk0C);
                    Ch_SetSysMotion(ctrl->unk0C, 1, entry->cmd);
                    frames = Ch_GetSeqFrame(ctrl->unk0C);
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
            effect_motion_seq_end(ctrl, 0);
            break;
        case -2:
            ctrl->timer = 0;
            ctrl->unk1A = 0;
            break;
        case -3:
            effect_motion_seq_end(ctrl, 1);
            break;
        case -4:
            ctrl->done = 1;
            break;
        case -5:
            effect_motion_seq_end(ctrl, 3);
            break;
        case -6:
            effect_motion_seq_end(ctrl, 2);
            break;
        case -7:
            if (frames <= 0) {
                s32 mode = ctrl->mode;
                if (mode == 0) {
                    frames = MsEffectSetMotion(ctrl->unk08, 0x10);
                    if (frames <= mode) {
                        frames = 1;
                    }
                } else {
                    frames = 1;
                }
            }
            ctrl->timer = frames;
            ctrl->idx--;
            break;
        default:
            ctrl->timer = entry->arg;
            break;
        }
    }

    return ctrl->done;
}

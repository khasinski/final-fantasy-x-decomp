#include "p9_overlay.h"

typedef struct Ovl09142Entry {
    int id;
    int trigger;
    void (*cb)(void *);
    void *arg;
} Ovl09142Entry;

typedef struct Ovl09142Ctrl {
    Ovl09142Entry *entries;
    void *ctx;
    int idx;
    int total;
} Ovl09142Ctrl;

void Ch_SetSysMotion(void *ctx, int a1, int id);
int Ch_GetSeqFrame(void *ctx);
int Ch_MotionGetFrame(void *ctx);
void Ch_ResetMotion(void *ctx);

void effect_sys_motion_seq_init(Ovl09142Ctrl *ctrl, Ovl09142Entry *entries, void *ctx)
{
    func_002EF0D0(ctrl, 0, sizeof(Ovl09142Ctrl));
    ctrl->entries = entries;
    ctrl->ctx = ctx;
}

void effect_sys_motion_seq_update(Ovl09142Ctrl *ctrl)
{
    Ovl09142Entry *entries = ctrl->entries;
    int flag;

    if (entries[ctrl->idx].id == 0) {
        return;
    }
    if (ctrl->total == 0) {
        Ch_SetSysMotion(ctrl->ctx, 1, entries[ctrl->idx].id);
        ctrl->total = Ch_GetSeqFrame(ctrl->ctx);
        if (ctrl->total == -1) {
            while (entries[ctrl->idx].id != 0) {
                ctrl->idx++;
            }
        }
    }
    flag = 0;
    if (entries[ctrl->idx].trigger == 0) {
        if (ctrl->total == (Ch_MotionGetFrame(ctrl->ctx) >> 8) + 1) {
            flag = 1;
        }
    } else {
        if (entries[ctrl->idx].trigger == (Ch_MotionGetFrame(ctrl->ctx) >> 8) + 1) {
            flag = 1;
        }
    }
    if (flag != 0) {
        ctrl->idx++;
        if (entries[ctrl->idx].id == 0) {
            return;
        }
        Ch_ResetMotion(ctrl->ctx);
        Ch_SetSysMotion(ctrl->ctx, 1, entries[ctrl->idx].id);
        ctrl->total = Ch_GetSeqFrame(ctrl->ctx);
    }
    if (entries[ctrl->idx].cb != 0) {
        entries[ctrl->idx].cb(entries[ctrl->idx].arg);
    }
}

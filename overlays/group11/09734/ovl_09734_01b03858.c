#include "sys_motion_seq.h"

extern void Ch_SetSysMotion(struct Chr *, int, int);
extern int Ch_GetSeqFrame(struct Chr *chr);
extern int Ch_MotionGetFrame(struct Chr *chr);
extern void Ch_ResetMotion(struct Chr *chr);

/* The motion ends at endFrame, or at the end of its sequence if that is 0. */
static __inline__ int motion_done(SysMotionSeq *seq, SysMotionEntry *entry)
{
    if (entry->endFrame == 0) {
        return seq->seqFrame == (Ch_MotionGetFrame(seq->chr) >> 8) + 1;
    }
    return entry->endFrame == (Ch_MotionGetFrame(seq->chr) >> 8) + 1;
}

void effect_sys_motion_seq_update(SysMotionSeq *seq)
{
    SysMotionEntry *entries = seq->entries;
    int done;

    if (entries[seq->index].motion == 0) {
        return;
    }

    if (seq->seqFrame == 0) {
        Ch_SetSysMotion(seq->chr, 1, entries[seq->index].motion);
        seq->seqFrame = Ch_GetSeqFrame(seq->chr);
        if (seq->seqFrame == -1) {
            while (entries[seq->index].motion != 0) {
                seq->index++;
            }
        }
    }

    done = motion_done(seq, &entries[seq->index]);

    if (done) {
        seq->index++;
        if (entries[seq->index].motion == 0) {
            return;
        }
        Ch_ResetMotion(seq->chr);
        Ch_SetSysMotion(seq->chr, 1, entries[seq->index].motion);
        seq->seqFrame = Ch_GetSeqFrame(seq->chr);
    }

    if (entries[seq->index].callback != 0) {
        entries[seq->index].callback(entries[seq->index].callbackArg);
    }
}

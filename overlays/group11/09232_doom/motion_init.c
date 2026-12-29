#include "motion_types.h"
#include "shared/battle/resident_api.h"


void effect_sys_motion_seq_init(SysMotionSeq *seq, SysMotionEntry *entries, struct Chr *chr)
{
    memset(seq, 0, sizeof(*seq));
    seq->entries = entries;
    seq->chr = chr;
}

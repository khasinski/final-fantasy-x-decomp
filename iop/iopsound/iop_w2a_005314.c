#include "iopsound.h"

#include "types/Track.h"

extern void func_0051DC(Track *, s32);

void func_005314(void *seq, void *q, Track *trk) {
#if IOP_SOUND_VERSION != 0x136
    s32 v;
#endif

    trk->unk133 = *trk->ptr++;
#if IOP_SOUND_VERSION != 0x136
    v = trk->unk128 * trk->unk133;
    v >>= 5;
    trk->unk126 = v;
    func_0051DC(trk, trk->unk126);
#endif
}

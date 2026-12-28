#include "iopsound.h"

#include "types/Track.h"

extern void func_0051DC(Track *, s32);

void func_0052B0(void *seq, void *q, Track *trk) {
    s32 v = (trk->ptr[0] + (trk->ptr[1] << 7)) - 8192;

#if IOP_SOUND_VERSION != 0x136
    trk->unk128 = v;
#endif
    v *= trk->unk133;
    v >>= 5;
    trk->unk126 = v;
    trk->ptr += 2;
    func_0051DC(trk, trk->unk126);
}

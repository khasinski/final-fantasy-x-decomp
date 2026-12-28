#include "iopsound.h"

#include "types/Track.h" /* size 0x13C = 316 */

#include "types/Voice.h"

#include "types/DriverState.h"

extern DriverState *D_01936C;
extern Voice *D_0192F0;
extern s32 D_019328;

#if IOP_SOUND_VERSION == 0x136
s32 func_007D38(s32 se_id, s32 ticks) {
    Track *trk;
    ticks *= 96;
    ticks /= 60;
    trk = D_01936C->se_tracks;
#else
s32 func_007D38(s32 se_id, s32 time) {
    Track *trk;
    s32 ticks;
    time *= 3;
    trk = D_01936C->se_tracks;
    ticks = time * 32;
    if (D_019328 != 120) {
        ticks *= 60;
        ticks /= 50;
    }
    ticks /= 60;
#endif

    do {
        if (trk->ptr != NULL) {
            if (se_id == -1 || trk->se_id == se_id) {
                trk->vol_step = (0x800 - trk->vol) / ticks;
                trk->vol_cnt = ticks;
                trk->flagsEC |= 0x100;
            }
        }
    } while (++trk < D_01936C->se_tracks + 24);
    return 0;
}

s32 func_007E44(s32 se_id, s32 pan) {
    Track *trk;

    pan = (pan + 64) << 12;
    trk = D_01936C->se_tracks;
    do {
        if (trk->ptr != NULL) {
            if (se_id == -1 || trk->se_id == se_id) {
                D_0192F0[trk->voice_idx].flags68 |= 2;
                trk->pan = pan;
                trk->pan_cnt = 0;
            }
        }
    } while (++trk < D_01936C->se_tracks + 24);
    return 0;
}

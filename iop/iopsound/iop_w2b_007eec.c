#include "iopsound.h"

#include "types/Track.h" /* size 0x13C = 316 */

#include "types/DriverState.h"

extern s32 D_019328;
extern DriverState *D_01936C;

s32 func_007EEC(s32 se_id, s32 time, s32 target) {
    Track *trk;

    target += 64;
    target <<= 12;
    target |= 0x800;
    time *= 96;
#if IOP_SOUND_VERSION != 0x136
    if (D_019328 != 120) {
        time *= 60;
        time /= 50;
    }
#endif
    time /= 60;

    trk = D_01936C->se_tracks;
    do {
        if (trk->ptr != NULL) {
            if (se_id == -1 || trk->se_id == se_id) {
                trk->pan_step = (target - trk->pan) / time;
                trk->pan_cnt = time;
            }
        }
        trk++;
    } while (trk < D_01936C->se_tracks + 24);

    return 0;
}

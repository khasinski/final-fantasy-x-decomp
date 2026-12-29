#ifndef FFX_OEF2_SOUND_H
#define FFX_OEF2_SOUND_H

#include "ffx/types.h"

/* The low 16 bits track overlay owners. The high 16 hold one reference
 * per Opus resource. opu_se acquires it and op_et_monster_free releases it. */
enum {
    OEF2_OVERLAY_MASK = 0xFFFF,
    OEF2_RESOURCE_MASK_FIRST = 0x10000,
    CUE_VOLUME_MAX = 127,
    CUE_VOLUME_UNITY = 256,
    CUE_PAN_CENTER = 64
};

int op_oef2_stream_cue(Oef2SoundCue *cue, int channel, int unusedMask);
int op_oef2_se_on(Oef2SoundCue *cue, int pan, int volumeScale);
int op_oef2_se_3d_on(Oef2SoundCue *cue, const float *position, int volumeScale);
int op_oef2_se_3d_move(Oef2SoundCue *cue, const float *position, int volumeScale);
void op_oef2_se_fade_out(Oef2SoundCue *cue, int duration);

#endif

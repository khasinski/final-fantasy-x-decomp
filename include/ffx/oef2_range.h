#ifndef FFX_OEF2_RANGE_H
#define FFX_OEF2_RANGE_H

#include "ffx/oef2.h"

/* Inclusive resource ranges used when loading effects and starting cues. */
int op_oef2_tex_clut_cue_multi(Oef2Hdr *resource, u16 start, u16 end, int mask);
int op_oef2_sound_cue_multi(Oef2Hdr *res, u16 from, u16 to, int flags);

#endif

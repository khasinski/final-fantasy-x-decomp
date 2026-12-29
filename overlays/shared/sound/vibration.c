#include "shared/target/effect_targets.h"

/* F3 TU rank 111 without its first function (func_01B03A88, a 16-byte lq/sq a3 copy, see
 * saved_background_color.c). */

void effect_vibrate_stream_play(struct Oef2Hdr *res, int idx, int effect)
{
    TkSetVibrateStream(7, effect, op_oef2_a_get(res, 9, idx));
}

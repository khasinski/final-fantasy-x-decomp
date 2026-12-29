/* Overlay 9250: particle and scene helpers. */
#include "shared/particle/looping_particle.h"
#include "shared/battle/effect_api.h"

extern int g_effect_frame;
extern char g_msg_s1_smoke_close[];

int shield_break_smoke_update(Slot80 *p)
{
    return RunPart(p);
}

int shield_break_smoke_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_smoke_close, g_effect_frame);
    return FreePart(p);
}

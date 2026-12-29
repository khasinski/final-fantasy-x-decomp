/* Overlay 9250: particle and scene helpers. */
#include "shared/particle/looping_particle.h"
#include "shared/battle/effect_api.h"

extern int g_effect_frame;
extern char g_msg_s1_shield_close[];

int shield_break_shield_update(Slot80 *p)
{
    return RunPart(p);
}

int shield_break_shield_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_shield_close, g_effect_frame);
    return FreePart(p);
}

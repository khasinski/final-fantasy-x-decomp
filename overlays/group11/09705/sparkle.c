#include "shared/particle/looping_particle.h"
/* Overlay 09705: particle update and cleanup callbacks. */
extern int g_effect_frame;
extern char g_msg_s1_kirakira_close[];
int effect_debug_log(char *, ...);

int celestial_mirror_sparkle_update(Slot80 *p)
{
    return RunPart(p);
}

int celestial_mirror_sparkle_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_kirakira_close, g_effect_frame);
    return FreePart(p);
}

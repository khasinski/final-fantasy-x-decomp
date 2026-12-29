#include "shared/particle/looping_particle.h"
/* Overlay 09709: particle update and cleanup callbacks. */
extern int g_effect_frame;
extern char g_msg_s1_hamonlight_close[];
int effect_debug_log(char *, ...);

int macalania_spring2_ripple_light_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamonlight_close, g_effect_frame);
    return FreePart(p);
}

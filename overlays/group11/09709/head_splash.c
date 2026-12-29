#include "shared/particle/looping_particle.h"
/* Overlay 09709: particle update and cleanup callbacks. */
extern int g_effect_frame;
extern char g_msg_s1_splash_head_close[];
int effect_debug_log(char *, ...);

int macalania_spring2_head_splash_update(Slot80 *p)
{
    return RunPart(p);
}

int macalania_spring2_head_splash_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_head_close, g_effect_frame);
    return FreePart(p);
}

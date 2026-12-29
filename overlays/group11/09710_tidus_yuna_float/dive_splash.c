#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
int effect_debug_log(char *fmt, ...);
extern char g_msg_s1_splash_dive_close[];

int macalania_spring3_dive_splash_update(Slot80 *p)
{
    return RunPart(p);
}

int macalania_spring3_dive_splash_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_dive_close, g_effect_frame);
    return FreePart(p);
}

#include "shared/particle/looping_particle.h"
/* Overlay 09540: particle update and cleanup callbacks. */
extern int g_effect_frame;
extern char g_msg_s1_splash_close[];
int effect_debug_log(char *, ...);

int kilika_port_splash_update(Slot80 *p)
{
    return RunPart(p);
}

int kilika_port_splash_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_close, g_effect_frame);
    return FreePart(p);
}

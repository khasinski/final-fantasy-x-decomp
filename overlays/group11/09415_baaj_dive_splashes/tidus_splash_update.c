#include "shared/particle/looping_particle.h"
extern int g_effect_frame;
int effect_debug_log(char *,...);
extern char g_msg_tida_splash_close[];

int sahagin_dive_tidus_splash_update(Slot80 *p)
{
    return RunPart(p);
}

int sahagin_dive_tidus_splash_close(Slot80 *p)
{
    FreePart(p);
    effect_debug_log(g_msg_tida_splash_close,g_effect_frame);
    return 1;
}

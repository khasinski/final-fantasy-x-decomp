#include "shared/particle/looping_particle.h"
extern int g_effect_frame;
int effect_debug_log(char *,...);
extern char g_msg_landsplash_close[];

int sahagin_dive_landsplash_update(Slot80 *p)
{
    return RunPart(p);
}

int sahagin_dive_landsplash_close(Slot80 *p)
{
    FreePart(p);
    effect_debug_log(g_msg_landsplash_close,g_effect_frame);
    return 1;
}

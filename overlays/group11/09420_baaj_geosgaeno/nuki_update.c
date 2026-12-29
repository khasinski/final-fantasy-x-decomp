/* Battle-effect overlay 09420: byte-exact C helpers and callbacks. */
#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s1_nuki_close[];


int effect_debug_log(char *fmt, ...);

int geosgano_nuki_update(Slot80 *p)
{
    return RunPart(p);
}

int geosgano_nuki_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_nuki_close, g_effect_frame);
    return FreePart(p);
}

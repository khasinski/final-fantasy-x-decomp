/* Battle-effect overlay 09584: byte-exact C helpers and callbacks. */
#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s1_seymour_close[];



int effect_debug_log(char *fmt, ...);

int seymour_pyrefly_seymour_update(Slot80 *p)
{
    return RunPart(p);
}

int seymour_pyrefly_seymour_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_seymour_close, g_effect_frame);
    return FreePart(p);
}

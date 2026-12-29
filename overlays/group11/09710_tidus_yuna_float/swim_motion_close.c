#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
int effect_debug_log(char *fmt, ...);
extern char g_msg_s1_swimmove_close[];

int macalania_spring3_swimmove_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_swimmove_close, g_effect_frame);
    return FreePart(p);
}

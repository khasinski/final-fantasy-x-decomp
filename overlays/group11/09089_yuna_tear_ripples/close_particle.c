/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01008..0x01B01058 (destroy callback, 1 function).
 * Also covers identical destroy callbacks at 0x01B011E8, 0x01B014E0, 0x01B01808.
 */
#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_part_close[];

extern int effect_debug_log(char *, ...);

int spring_part_close(Slot80 *o)
{
    effect_debug_log(g_msg_part_close, g_effect_frame);
    return FreePart(o);
}

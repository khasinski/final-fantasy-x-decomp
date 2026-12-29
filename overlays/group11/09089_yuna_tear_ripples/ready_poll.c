/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01A00..0x01B01ABC (2 functions).
 */
#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;

int effect_callback08_stub(void)
{
    return 1;
}

#include "shared/task/timed/timed_effect_ready_preincrement.inc.c"

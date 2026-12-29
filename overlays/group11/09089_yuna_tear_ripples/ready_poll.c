/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01A00..0x01B01ABC (2 functions).
 */
#include "common.h"

#include "shared/battle/resident_api.h"
extern int D_01B005D8;
extern int D_01B005DC;
extern int g_motion_ready;
extern int g_effect_id;


int effect_callback08_stub(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B005D8
#define SHARED_S2 D_01B005DC
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/task/timed/timed_effect_ready_preincrement.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#include "shared/battle/resident_api.h"
/* Twin functions 0x01B00C00..0x01B00CC4 in 09575 (0x01B00C60..0x01B00D24 in 09574). */
extern int g_caster_id;
extern int MsGetMotionNum(int);

int blaster_caster_motion_start(void)
{
    int r = MsGetMotionNum(g_caster_id);
    if ((unsigned int)(r - 177) < 2) {
        MsEffectSetMotion(g_caster_id, 178);
    } else if ((unsigned int)(r - 185) < 2) {
        MsEffectSetMotion(g_caster_id, 186);
    }
    return 1;
}

int blaster_caster_motion_wait(void)
{
    if (MsEffectCheckMotion(g_caster_id) == -1) {
        MsEffectEndMotion(g_caster_id, 0);
        return 0;
    }
    return 1;
}

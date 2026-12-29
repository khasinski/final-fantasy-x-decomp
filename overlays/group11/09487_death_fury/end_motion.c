#include "common.h"
#include "shared/battle/resident_api.h"

extern int g_effect_id;
extern int g_caster_id;
extern int g_end_motion_started;
extern int g_hit_target_count;
extern int g_hit_started_count;


int death_fury_end_motion_init(void)
{
    g_end_motion_started = 0;
}

int death_fury_end_motion_update(void)
{
    if (g_end_motion_started == 0) {
        if ((g_hit_target_count == 1 && g_hit_started_count == 1) || (g_hit_target_count - 1 == g_hit_started_count)) {
#ifdef FFX_EFFECT_JP
            MsEffectSetMotion(g_caster_id, 114);
#else
            MsEffectPlayEndMotion(g_effect_id);
#endif
            g_end_motion_started++;
        }
    } else {
        if (MsEffectCheckMotion(g_caster_id) == -1) {
            return 0;
        }
    }
    return 1;
}

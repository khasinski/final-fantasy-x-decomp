#include "common.h"
#include "shared/battle/resident_api.h"
#include "scene.h"

extern int g_effect_id;
extern int g_caster_motion_seq_done;

extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);

void energy_rain_uw_init_state(void)
{
    EnergyRainWork *w = g_scene_work;

    effect_target_get_pos(-1, &w->origin, 0);
    w->yaw = effect_target_get_yaw(-1);
    w->success = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
    w->afterimage = -1;
    w->finished = 0;
    g_caster_motion_seq_done = 1;
}

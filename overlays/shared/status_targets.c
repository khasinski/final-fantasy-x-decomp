#include "shared/battle/overdrive/reels_scene_work.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

extern void reels_status_ball_flight_task_with_se(P8Task *);

extern void reels_status_ball_aura_start(TrailFlight *, s32);
extern struct Chr *effect_caster_weapon_get_handle(void);
extern void effect_caster_weapon_get_pos(float *);
extern void effect_caster_weapon_hide(void);
extern void effect_target_get_pos(s32, float *, s32);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern float vec3_distance(float *, float *);

#define REELS_STATUS_FLIGHT_TASK reels_status_ball_flight_task_with_se
#include "reels_status_throw_targets.inc.c"

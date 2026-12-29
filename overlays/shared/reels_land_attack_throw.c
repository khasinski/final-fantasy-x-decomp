#include "shared/battle/overdrive/reels_scene_work.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern void reels_attack_ball_flight_task_with_return(P8Task *);
extern void particle_fade_out_60f_tick(P8PObj *);
extern void effect_caster_weapon_get_pos(void *);
extern void effect_target_get_pos(s32, void *, s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern float vec3_distance(void *, void *);

#define REELS_ATTACK_FLIGHT_TASK reels_attack_ball_flight_task_with_return
#define REELS_ATTACK_AURA 13
#include "reels_attack_throw_step.inc.c"

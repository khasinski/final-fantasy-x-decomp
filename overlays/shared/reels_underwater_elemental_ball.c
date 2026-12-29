#include "reels_underwater_scene_work.h"
#include "vu0.h"
#include "weapon_api.h"

extern void reels_elem_hit_start_with_se(TrailFlight *item, float *rot, s32 kind);
extern void sceVu0UnitMatrix(float (*m)[4]);
extern void seeded_trail_draw_zbias(SeededTrail *trail, float (*m)[4], float *v);

#define REELS_ELEM_FLIGHT_TASK reels_elem_ball_flight_task_underwater
#define REELS_BALL_DRAW blitz_weapon_draw_mdc_underwater
#define REELS_TRAIL_DRAW seeded_trail_draw_zbias
#include "reels_elem_ball_flight.inc.c"

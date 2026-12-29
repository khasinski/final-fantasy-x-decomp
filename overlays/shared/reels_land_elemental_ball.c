#include "shared/battle/overdrive/reels_scene_work.h"
#include "vu0.h"

extern void sceVu0UnitMatrix(float (*)[4]);
extern void reels_elem_spawn_particles(s32, float *);
extern void reels_elem_hit_start_with_se(TrailFlight *, float *, s32);
extern void seeded_trail_draw(SeededTrail *, float (*)[4], float *);
extern void blitz_weapon_draw_mdc(float *, float *, s32);

#define REELS_ELEM_FLIGHT_TASK reels_elem_ball_flight_task_with_se
#define REELS_BALL_DRAW blitz_weapon_draw_mdc
#define REELS_TRAIL_DRAW seeded_trail_draw
#include "reels_elem_ball_flight.inc.c"

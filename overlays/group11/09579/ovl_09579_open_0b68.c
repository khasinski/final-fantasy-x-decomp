#define OPEN_RING_ANG_TBL g_sweep_angles
#define OPEN_RING_DIST g_breath_distance
#define OPEN_RING_VEL_Y g_breath_height_delta
#define OPEN_RING_FRAME g_breath_frame
#define OPEN_RING_DUR g_breath_travel_frames
#define OPEN_RING_START_FN aqua_breath_mouth_mist_bone72_seq
#define OPEN_RING_NEXT_FN rcef_arc_wave_emitter_task
#define OPEN_RING_PARTICLE_FN rcef_spark_trail_parent_task_thunk
#define OPEN_RING_TRAIL_FN rcef_kick_par_fade_in_task
#define OPEN_RING_SPAWN_FN aqua_breath_ring_particle_spawn
#define OPEN_RING_STEP_FN aqua_breath_ring_sweep_seq
#define OPEN_RING_V0_X 0.0f
#define OPEN_RING_BONE 0x48
#include "../../open_ring_spawn.inc.c"

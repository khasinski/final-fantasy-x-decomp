#include "shared/ego/paired_beams.h"
#include "scene_state.h"

extern void power_wave_orb_decay_task(EgoTaskCall *);

#define SHARED_FN power_wave_orb_decay_start
#define SHARED_TASK power_wave_orb_decay_task
#define SHARED_RES g_particle_cfg
#define SHARED_HEAP g_particle_heap_mgr
#include "group11/09622_power_wave/power_wave_orb_decay_start.inc.c"
#undef SHARED_FN
#undef SHARED_TASK
#undef SHARED_RES
#undef SHARED_HEAP

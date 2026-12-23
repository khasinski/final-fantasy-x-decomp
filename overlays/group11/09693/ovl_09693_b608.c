#include "p6_beam.h"
#include "externs.h"

extern void power_wave_orb_decay_task(EgoTaskCall *);

#define SHARED_FN power_wave_orb_decay_start
#define SHARED_TASK power_wave_orb_decay_task
#define SHARED_RES D_01B181CC
#define SHARED_HEAP D_01B181A0
#include "shared/func_01B0B3B8_09622.inc.c"
#undef SHARED_FN
#undef SHARED_TASK
#undef SHARED_RES
#undef SHARED_HEAP

#include "particle_runtime.h"

extern float D_01B00748;
extern float D_01B00760;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern float D_01B00A00[4];
extern float D_01B00AB0[4];

extern void sceVu0CopyVector(void *, void *);

#define SHARED_FN reaper_orbit_part3_init
#include "shared/func_01B03DB8_09487.inc.c"
#undef SHARED_FN

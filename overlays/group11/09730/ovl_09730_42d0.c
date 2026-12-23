#include "particle_runtime.h"
#include "ovl_resident.h"

extern float D_01B00748;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern u8 D_01B00A00[];


#define SHARED_FN reaper_portal_part0_init
#include "shared/func_01B042D0_09487.inc.c"
#undef SHARED_FN

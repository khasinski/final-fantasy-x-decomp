#include "common.h"

#include "ovl_resident.h"
#include "types/MsgB860.h"

extern void MsScreenOffset(float, float);
extern void EgoNode_detach(void *);
extern void effect_clear_screen_offset(void *);

#define SHARED_FN EgoShake_visit
#include "shared/func_01B0B860_09557.inc.c"
#undef SHARED_FN

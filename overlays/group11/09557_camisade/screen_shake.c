#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/ego/camera/shake_visit_message.h"

extern void MsScreenOffset(float, float);
extern void EgoNode_detach(void *);
extern void effect_clear_screen_offset(void *);

#define SHARED_FN EgoShake_visit
#include "shared/ego/camera/shake_visit.inc.c"
#undef SHARED_FN

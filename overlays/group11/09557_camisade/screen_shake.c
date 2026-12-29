#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/ego/camera/shake_visit_message.h"

extern void MsScreenOffset(float, float);
extern void EgoNode_detach(void *);
extern void effect_clear_screen_offset(void *);

#include "shared/ego/camera/shake_visit.inc.c"

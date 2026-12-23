#include "vu0.h"
#include "effect_camera.h"
#include "common.h"

#include "ovl_resident.h"
#include "../../types/Ovl09474Work_20f0.h"

extern Ovl09474Work_20f0 *D_01B0A480;

extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

#define SHARED_FN yojimbo_summon_camera_init
#define SHARED_S1 D_01B0A480
#define SHARED_S2 effect_camera_init
#define SHARED_S3 effect_camera_get_slot
#include "shared/func_01B020F0_09474.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

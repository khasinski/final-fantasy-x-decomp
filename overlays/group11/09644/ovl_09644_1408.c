#include "vu0.h"
#include "effect_camera.h"
#include "common.h"

#include "ovl_resident.h"
#include "../../types/Ovl09474Work_20f0.h"

extern Ovl09474Work_20f0 *D_01B08A90;

extern void func_01B06158(int);
extern EffectCamera *func_01B06488(int);

#define SHARED_FN ovl_09644_1408
#define SHARED_S1 D_01B08A90
#define SHARED_S2 func_01B06158
#define SHARED_S3 func_01B06488
#include "shared/func_01B020F0_09474.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#include "shared/math/vector_ops.h"
#include "shared/camera/effect_camera.h"
#include "shared/battle/resident_api.h"
#include "shared/yojimbo_scene.h"

extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

#include "shared/yojimbo_camera_init.inc.c"

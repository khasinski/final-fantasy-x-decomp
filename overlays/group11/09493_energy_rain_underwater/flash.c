#include "shared/color/color_track.h"
#include "common.h"

#include "group11/09436_energy_rain/energy_rain_flash.h"

extern Ovl09436Work *g_scene_work;

extern void effect_color_flash_start(void *, int);

#define SHARED_FN energy_rain_flash_start
#define SHARED_S1 g_scene_work
#define SHARED_S2 effect_color_flash_start
#include "group11/09436_energy_rain/energy_rain_flash_start.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

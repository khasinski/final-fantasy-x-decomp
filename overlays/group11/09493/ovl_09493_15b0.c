#include "color_track.h"
#include "common.h"

#include "../../types/Ovl09436Work.h"

extern Ovl09436Work *D_01B08E28;

extern void effect_color_flash_start(void *, int);

#define SHARED_FN energy_rain_flash_start
#define SHARED_S1 D_01B08E28
#define SHARED_S2 effect_color_flash_start
#include "shared/func_01B01C48_09436.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

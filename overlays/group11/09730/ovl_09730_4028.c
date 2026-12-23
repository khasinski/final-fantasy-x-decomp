#include "common.h"
#include "ffx/chr_shade.h"
#include "ovl_resident.h"

extern void *D_01B00658;
extern float D_01B00754;
extern float D_01B00AA0;
extern int D_01B00AA4;
extern int D_01B00AA8;

extern void death_fury_draw_glow_model(float);

#define SHARED_FN reaper_fade_update
#define SHARED_S1 D_01B00AA4
#define SHARED_S2 D_01B00AA0
#define SHARED_S3 D_01B00754
#define SHARED_S4 death_fury_draw_glow_model
#define SHARED_S5 D_01B00AA8
#include "shared/func_01B04110_09487.inc.c"
#include "ovl_resident.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

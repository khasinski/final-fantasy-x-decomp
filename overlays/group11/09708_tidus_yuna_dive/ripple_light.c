#include "shared/particle/looping_particle.h"
#include "shared/battle/resident_api.h"
extern int g_effect_frame;
extern struct Chr *g_tidus_chr;
extern struct Chr *g_yuna_chr;
extern float g_ripple_light_tidus_surface_y;
extern float g_ripple_light_yuna_surface_y;
extern Slot80 g_ripple_light_parts[];
extern char g_msg_s1_hamonlight_init[];

extern void lake_build_surface_mtx_bone3(void *, struct Chr *, float, float);
extern int effect_debug_log(char *, ...);

#define SHARED_INIT_MESSAGE g_msg_s1_hamonlight_init
#include "shared/battle/environment/lake_ripple_light_init.inc.c"
#undef SHARED_INIT_MESSAGE

#define SHARED_FIRST_CHR g_tidus_chr
#define SHARED_FIRST_SURFACE_Y g_ripple_light_tidus_surface_y
#define SHARED_SECOND_CHR g_yuna_chr
#define SHARED_SECOND_SURFACE_Y g_ripple_light_yuna_surface_y
#include "shared/battle/environment/lake_ripple_light_update.inc.c"
#undef SHARED_FIRST_CHR
#undef SHARED_FIRST_SURFACE_Y
#undef SHARED_SECOND_CHR
#undef SHARED_SECOND_SURFACE_Y

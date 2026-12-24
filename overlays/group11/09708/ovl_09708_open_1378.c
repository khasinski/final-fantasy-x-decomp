#include "looping_particle.h"
#include "ovl_resident.h"
extern int g_effect_frame;
extern struct Chr *g_tidus_chr;
extern struct Chr *g_yuna_chr;
extern float g_ripple_light_tidus_surface_y;
extern float g_ripple_light_yuna_surface_y;
extern Slot80 g_ripple_light_parts[];
extern char g_msg_s1_hamonlight_init[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, struct Chr *, float, float);
extern int effect_debug_log(char *, ...);

#define SHARED_FN lake_ripple_light_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 g_msg_s1_hamonlight_init
#define SHARED_S3 g_effect_frame
#include "shared/func_01B01378_09708.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN lake_ripple_light_update
#define SHARED_S1 g_ripple_light_parts
#define SHARED_S2 lake_build_surface_mtx_bone3
#define SHARED_S3 g_tidus_chr
#define SHARED_S4 g_ripple_light_tidus_surface_y
#define SHARED_S5 g_yuna_chr
#define SHARED_S6 g_ripple_light_yuna_surface_y
#include "shared/func_01B01428_09708.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6

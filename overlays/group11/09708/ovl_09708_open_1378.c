#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B00C30;
extern int D_01B00C34;
extern int D_01B00C38;
extern float D_01B0063C;
extern float D_01B00640;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern Slot80 D_01B00930[];
extern char D_01B02820[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, int, float, float);
extern int func_01B02430(char *, ...);

#define SHARED_FN lake_ripple_light_init
#define SHARED_S1 func_01B02430
#define SHARED_S2 D_01B02820
#define SHARED_S3 D_01B00C30
#define SHARED_S4 D_01B00678
#define SHARED_S5 D_01B00670
#include "shared/func_01B01378_09708.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN lake_ripple_light_update
#define SHARED_S1 D_01B00930
#define SHARED_S2 lake_build_surface_mtx_bone3
#define SHARED_S3 D_01B00C34
#define SHARED_S4 D_01B0063C
#define SHARED_S5 D_01B00C38
#define SHARED_S6 D_01B00640
#define SHARED_S7 D_01B00678
#define SHARED_S8 D_01B00670
#include "shared/func_01B01428_09708.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8

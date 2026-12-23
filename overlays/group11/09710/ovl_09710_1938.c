#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B007C0;
extern float D_01B007C4;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00940[];
extern int D_01B012C0;
extern int D_01B012C4;
extern int D_01B012C8;
extern char D_01B04BB0[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, int, float, float);
extern int func_01B03970(char *, ...);

#define SHARED_FN lake_ripple_light_init
#define SHARED_S1 func_01B03970
#define SHARED_S2 D_01B04BB0
#define SHARED_S3 D_01B012C0
#define SHARED_S4 D_01B00808
#define SHARED_S5 D_01B00800
#include "shared/func_01B01378_09708.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN lake_ripple_light_update
#define SHARED_S1 D_01B00940
#define SHARED_S2 lake_build_surface_mtx_bone3
#define SHARED_S3 D_01B012C8
#define SHARED_S4 D_01B007C0
#define SHARED_S5 D_01B012C4
#define SHARED_S6 D_01B007C4
#define SHARED_S7 D_01B00808
#define SHARED_S8 D_01B00800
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

#include "common.h"

#include "ovl_resident.h"
#include "clip_vert.h"
typedef unsigned long u64;

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern float D_01B00C00[3];

extern void func_01B03158(void);
extern void func_01B03198(void);
extern void func_01B031B8(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba);
extern void func_01B03480(s32 *dst, float *src);
extern void sceVu0DivVectorXYZ(float *, float *, float);

#define SHARED_FN func_01B03498
#define SHARED_S1 func_01B03158
#define SHARED_S2 func_01B03480
#define SHARED_S3 func_01B031B8
#define SHARED_S4 func_01B03198
#include "shared/func_01B03E68_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN func_01B03658
#define SHARED_S1 D_01B00C00
#define SHARED_S2 func_01B03498
#include "shared/func_01B04028_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

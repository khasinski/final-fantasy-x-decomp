#include "ffx/oef2.h"
#include "paired_effect.h"
#include "p6_messages.h"

extern void *g_SgPacketPtr;
extern void *D_01B004D8;
extern u8 D_01B00960[];
extern u8 D_01B00998[];

extern void func_01B0BD88(EgoFadeTask *);
extern void func_01B16C58(void *);
extern void func_01B17060(void *);
extern void func_01B0D110(void *);
extern void func_01B0CF18(void *);

#define SHARED_FN func_01B0BF68
#define SHARED_S1 func_01B0BD88
#define SHARED_S2 func_01B16C58
#define SHARED_S3 func_01B17060
#define SHARED_S4 func_01B0D110
#define SHARED_S5 func_01B0CF18
#include "ovl_resident.h"
#include "shared/func_01B0BF88_09622.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

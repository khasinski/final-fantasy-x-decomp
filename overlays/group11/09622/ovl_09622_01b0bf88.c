#include "ffx/oef2.h"
#include "p6_fade_model.h"
#include "p6_messages.h"
#include "p6_pair.h"

extern void *g_SgPacketPtr;
extern void *D_01B004D8;
extern u8 D_01B00960[];
extern u8 D_01B00998[];

extern void func_01B0BDA8(EgoFadeTask *);
extern void func_01B174D8(void *);
extern void func_01B178E0(void *);
extern void func_01B0D0D8(void *);
extern void func_01B0CEE0(void *);

#define SHARED_FN func_01B0BF88
#define SHARED_S1 func_01B0BDA8
#define SHARED_S2 func_01B174D8
#define SHARED_S3 func_01B178E0
#define SHARED_S4 func_01B0D0D8
#define SHARED_S5 func_01B0CEE0
#include "ovl_resident.h"
#include "shared/func_01B0BF88_09622.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

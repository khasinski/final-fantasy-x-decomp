#include "common.h"

#include "ovl_resident.h"
extern float D_01B0079C;
extern float D_01B007A8;
extern float D_01B007B4;
extern s32 D_01B00A40;
extern s32 D_01B00A48;

extern s32 effect_chr_get_team_side(s32);
extern float func_01B00E40(s32);
extern void MsGetMapCenter(void *);

#define SHARED_FN func_01B01038
#define SHARED_S1 effect_chr_get_team_side
#define SHARED_S2 D_01B00A40
#define SHARED_S3 D_01B00A48
#define SHARED_S4 func_01B00E40
#include "shared/func_01B01038_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

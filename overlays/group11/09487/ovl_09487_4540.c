#include "common.h"

#include "ovl_resident.h"
extern struct Chr *D_01B00658;
extern u8 D_01B00720;
extern float D_01B00760;
extern float D_01B00A30[4];
extern float D_01B00A40[4];
extern int D_01B00AC8;
extern u8 D_01B03408;

extern void effect_sys_motion_seq_init(void *, void *, struct Chr *);
struct Chr;

#define SHARED_FN reaper_chr_init
#define SHARED_S1 D_01B00AC8
#define SHARED_S2 D_01B00A40
#define SHARED_S3 D_01B00760
#define SHARED_S4 D_01B00A30
#define SHARED_S5 effect_sys_motion_seq_init
#define SHARED_S6 D_01B03408
#define SHARED_S7 D_01B00720
#include "shared/func_01B04540_09487.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7

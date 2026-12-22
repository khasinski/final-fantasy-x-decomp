#include "p6_pair.h"
#include "p6_messages.h"

extern u8 D_01B00720[];
extern u8 D_01B00750[];
extern u8 D_01B00960[];
extern u8 D_01B00998[];
extern u8 D_01B181A0[];
extern void *D_01B181CC;

extern void func_01B0B4C8(EgoDecayTask *);
extern void func_01B16C58(void *);
extern void func_01B17060(void *);
extern void func_01B0DA50(void *);
extern void func_01B11D68(void *);
extern void func_01B13B48(void *);
extern void func_01B15CA8(void *);

#define SHARED_FN func_01B0B608
#define SHARED_S1 func_01B0B4C8
#define SHARED_S2 func_01B16C58
#define SHARED_S3 func_01B17060
#define SHARED_S4 func_01B0DA50
#define SHARED_S5 func_01B11D68
#define SHARED_S6 func_01B13B48
#define SHARED_S7 D_01B181CC
#define SHARED_S8 D_01B181A0
#define SHARED_S9 func_01B15CA8
#include "shared/func_01B0B3B8_09622.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9

#include "common.h"

#include "../../types/Vec4Q.h"

extern int MsSetChrTargetDir(int id, int on, float f);
extern int func_01B03E48(int);
extern void func_01B04098(int, void *, int);
extern void func_01B05458(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

#define SHARED_FN func_01B00E00
#define SHARED_S1 func_01B04098
#define SHARED_S2 func_01B05458
#define SHARED_S3 vec3_dir_to_pitch_yaw
#define SHARED_S4 func_01B03E48
#include "shared/func_01B01700_09351.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

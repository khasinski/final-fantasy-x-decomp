#include "common.h"

#include "../../types/Vec4Q.h"

extern int MsSetChrTargetDir(int id, int on, float f);
extern int effect_target_get_chr_id(int);
extern void effect_target_get_pos(int, void *, int);
extern void func_01B075B8(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

#define SHARED_FN func_01B01700
#define SHARED_S1 effect_target_get_pos
#define SHARED_S2 func_01B075B8
#define SHARED_S3 vec3_dir_to_pitch_yaw
#define SHARED_S4 effect_target_get_chr_id
#include "shared/func_01B01700_09351.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

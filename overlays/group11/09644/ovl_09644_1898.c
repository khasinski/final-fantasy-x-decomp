#include "common.h"

#include "../../types/Ovl09474Work_31e8.h"

extern Ovl09474Work_31e8 *D_01B08A90;

extern void vec3_add_rotated_offset(void *, void *, void *);

#define SHARED_FN yojimbo_summon_offset_yojimbo
#define SHARED_S1 D_01B08A90
#define SHARED_S2 vec3_add_rotated_offset
#include "shared/func_01B03248_09474.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

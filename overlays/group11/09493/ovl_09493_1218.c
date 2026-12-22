#include "p8_types.h"

#include "ovl_resident.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float Ch_GetDataScale(void *);
extern void *effect_target_get_weapon_handle(int, int);

#define SHARED_FN ovl_09493_1218
#define SHARED_S1 effect_target_get_weapon_handle
#include "shared/func_01B018C8_09436.inc.c"
#undef SHARED_FN
#undef SHARED_S1

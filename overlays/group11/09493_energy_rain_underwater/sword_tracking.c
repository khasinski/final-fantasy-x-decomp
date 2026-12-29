#include "shared/battle/effect_types.h"

#include "shared/battle/resident_api.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float Ch_GetDataScale(void *);
extern void *effect_target_get_weapon_handle(int, int);

#define SHARED_FN energy_rain_track_sword_tip
#define SHARED_S1 effect_target_get_weapon_handle
#include "group11/09436_energy_rain/energy_rain_sword_tip.inc.c"
#undef SHARED_FN
#undef SHARED_S1

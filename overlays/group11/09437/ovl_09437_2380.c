#include "vu0.h"

#include "../../types/Ctx21B0.h"

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];
extern u8 effect_apply_damage_all[];
extern int g_combo_slash_frames[];

extern float op_random(float);
extern void effect_target_get_pos(int, void *, int);
extern int particle_mgr_start(void *, void *, float, int, int, int, void *);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#define SHARED_FN blitz_ace_combo_slashes_start
#define SHARED_S1 effect_target_get_pos
#define SHARED_S2 particle_mgr_start
#include "shared/func_01B02380_09437.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

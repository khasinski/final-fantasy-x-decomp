#include "particle_draw_setup.h"

extern ParticleScene9649 *D_01B0B1F8;

extern u8 *D_01B0B200;
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SHARED_FN hellfire_draw_mesh_mtx
#define SHARED_S1 effect_copy_screen_camera_mtx
#define SHARED_S2 D_01B0B1F8
#define SHARED_S3 D_01B0B200
#include "shared/func_01B023E0_09351.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

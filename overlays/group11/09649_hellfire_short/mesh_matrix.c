#include "shared/particle_draw_setup.h"

extern ParticleScene9649 *g_scene_work;

extern u8 *g_ppp_packet_ptr;
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SHARED_FN hellfire_draw_mesh_mtx
#define SHARED_S1 effect_copy_screen_camera_mtx
#define SHARED_S2 g_scene_work
#define SHARED_S3 g_ppp_packet_ptr
#include "shared/hellfire_draw_mesh_packet.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

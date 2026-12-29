#include "shared/draw/blur/blur_track.h"
#include "shared/particle/particle_shake.h"
#include "shared/particle/trail/model_trail.h"
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B02638..0x01B02830)
 * .text: 1 function (504 bytes)
 */
#include "common.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];

int particle_mgr_free(void *mgr, void *particle);
void vec3_add_rotated_offset(void *rot, void *pos, void *ofs);
void effect_target_make_scale_rot_mtx(int idx, void *dst, void *angles);
void *particle_mgr_start(void *mgr, void *particle, int index, float scale, int delay, int trigger, void *onFrame);
void effect_screen_blur_start(BlurTrack *track, int frames);
void effect_screen_shake_start(ParticleShake *track, int frames);
void effect_set_map_draw_group2(int on);

#define SHARED_FN bahamut_summon_landing_impact_start
#define SHARED_S1 g_scene_work
#define SHARED_S2 particle_mgr_free
#define SHARED_S3 g_particle_mgr
#define SHARED_S4 vec3_add_rotated_offset
#define SHARED_S5 effect_target_make_scale_rot_mtx
#define SHARED_S6 particle_mgr_start
#define SHARED_S7 effect_screen_blur_start
#define SHARED_S8 effect_screen_shake_start
#define SHARED_S9 effect_set_map_draw_group2
#include "group11/09212_bahamut_summon/bahamut_landing_impact.inc.c"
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

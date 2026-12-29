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

#include "group11/09212_bahamut_summon/bahamut_landing_impact.inc.c"

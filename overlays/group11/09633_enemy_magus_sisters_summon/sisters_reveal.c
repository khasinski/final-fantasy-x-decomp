#include "scene_work.h"
#include "shared/script/effect_script.h"
#include "shared/math/effect_interpolation.h"

extern float g_glide_in_frames[];
extern P8PppMgr g_particle_mgr;
extern MagusSummonWork *g_scene_work;

void magus_summon_set_back_color(int red, int green, int blue);
void effect_target_set_org_mtx_scale(int idx, float scale);
void effect_target_make_scale_rot_mtx(int, P8Mtx *, float *);
void effect_get_saved_back_color(int *out);
void *particle_mgr_start(P8PppMgr *, void *, int, float, int, int, int);
int particle_mgr_free(P8PppMgr *, void *);
void vec3_add_rotated_offset(float *rot, float *pos, float *ofs);
void mtx_scale_xyz(P8Mtx *, float);
void effect_color_flash_start(ColorTrack *, int);
void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
void effect_zoom_blur_start(ScreenProjection *, int);

#define MAGUS_SISTERS 0
#include "group11/09555_magus_sisters_summon/magus_backdrop.inc.c"

#define MAGUS_GLIDE_FRAMES g_glide_in_frames
#include "group11/09555_magus_sisters_summon/magus_sisters.inc.c"

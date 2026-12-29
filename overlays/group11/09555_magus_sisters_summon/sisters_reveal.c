#include "common.h"
#include "shared/math/vector_ops.h"
#include "scene_resources.h"
#include "magus_summon_scene_work.h"

extern float g_glide_in_frames[];

extern void effect_zoom_blur_start(ScreenProjection *, s32);

#define MAGUS_SISTERS 1
#define MAGUS_GLIDE_FRAMES g_glide_in_frames
#include "magus_sisters.inc.c"

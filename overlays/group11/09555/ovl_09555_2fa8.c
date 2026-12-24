#include "common.h"
#include "vector_ops.h"
#include "externs.h"
#include "scene.h"

extern float g_glide_in_frames[];

extern void effect_zoom_blur_start(ScreenProjection *, s32);

#define MAGUS_SISTERS 1
#define MAGUS_GLIDE_FRAMES g_glide_in_frames
#include "magus_sisters.inc.c"

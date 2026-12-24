#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"

extern s32 g_limit_fade_timer;
extern s32 g_framebuffer_captured;
extern Qword g_GsEnvTestEntry;

extern void effect_framebuffer_capture(void);
extern void effect_framebuffer_restore(void);

#define LIMIT_WINDOW_DRAW effect_limit_overlay_draw
#include "shared/limit_window_draw.inc.c"

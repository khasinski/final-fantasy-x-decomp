#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"
#include "externs.h"

extern Qword g_GsEnvTestEntry;

extern void effect_framebuffer_capture(void);
extern void effect_framebuffer_restore(void);
extern void TOBtlDrawWakkaLimitWindow(void);

#define LIMIT_WINDOW_DRAW reels_limit_window_draw
#define LIMIT_WINDOW_EXTRA
#include "shared/limit_window_draw.inc.c"

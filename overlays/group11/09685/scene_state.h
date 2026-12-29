#ifndef OVL_09685_EXTERNS_H
#define OVL_09685_EXTERNS_H

#include "shared/task/timed/timed_effect.h"

#define WINDOW_COUNT 9          /* windows of the Jecht Shot minigame */

/* Shared extern declarations for overlay container 09685. */
extern int g_effect_id;
extern void *g_effect_oef2;
extern int g_effect_frame;
extern int g_window_draw_hook_id;
extern int g_window_flags[WINDOW_COUNT];
extern int g_window_flags_prev[WINDOW_COUNT];
extern TtRing g_s1_tt_scene;    /* windows */
extern TtRing g_s2_tt_scene;    /* trail of the ball */

#endif /* OVL_09685_EXTERNS_H */

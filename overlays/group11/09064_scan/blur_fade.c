#include "common.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern int g_scan_blur_tt_scene;
extern int g_target_count;
extern void *g_target_chrs[];
extern void *g_target_weapon_chrs[];
extern int g_scan_finished;

extern void scan_draw_layered_blur(int, float);

int scan_blur_fade_step(void)
{
    if (g_libra_window_closed == 0) {
        if (g_scan_blur_tt_scene >= 6) {
            g_blur_alpha += 0.025000001f;
            if (g_blur_alpha > 1.0f) {
                g_blur_alpha = 1.0f;
            }
        }
    } else {
        g_blur_alpha -= 0.025000001f;
        if (g_blur_alpha < 0.0f) {
            g_blur_alpha = 0.0f;
        }
    }
    scan_draw_layered_blur(g_blur_stop_layer, g_blur_alpha);
    if (g_libra_window_closed != 0) {
        int i;
        for (i = 0; i < g_target_count; i++) {
            Ch_DrawSetSituation(g_target_chrs[i], 0);
        }
        for (i = 0; i < 2; i++) {
            if (g_target_weapon_chrs[i] != 0) {
                Ch_DrawSetSituation(g_target_weapon_chrs[i], 0);
            }
        }
        g_scan_finished = 1;
        return 0;
    }
    return 1;
}

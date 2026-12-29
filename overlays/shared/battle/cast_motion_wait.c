#include "common.h"

#include "resident_api.h"
#include "shared/particle/beam/beam_scene_globals.h"
extern void *g_overlay_header[];
extern float g_screen_offset_x;
extern float g_screen_offset_y;
extern int g_ready_sent;

void MsScreenOffset(float a, float b);

int effect_run_camera_tasks(void);
int effect_run_update_tasks(void);
int effect_empty_callback_stub(int a);
void effect_scene_init(void);
void effect_targets_init_battle(int a);
void effect_tex_clut_cue_range(void *a, int b, int c);
void effect_clear_blur_and_offset(void);
void effect_save_screen_color(void);
void effect_restore_screen_color(void);
void effect_set_map_color_mod(int a);
void effect_sound_cue_range(void *a, int b, int c);
void effect_task_pool_init(void);
void effect_task_run_group(int a);
void effect_list_pool_init(void);

int effect_ovl_init(int eff_id)
{
    void *res;

    g_effect_id = eff_id;
    effect_targets_init_battle(eff_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    res = g_effect_oef2_data;
    op_oef2_set2(res);
    effect_tex_clut_cue_range(res, 0, 1000);
    effect_sound_cue_range(res, 0, 1000);
    g_ready_sent = 0;
    return 0;
}

int effect_teardown_screen_state(int a)
{
    effect_restore_screen_color();
    effect_set_map_color_mod(0);
    effect_clear_blur_and_offset();
    return effect_empty_callback_stub(a);
}

int effect_wait_ready_and_start_cast_motion(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (g_ready_sent == 0) {
        int one = 1;

        MsEffectReady(g_effect_id, 1);
        g_ready_sent = one;
    }
    if (MsEffectMotionLevel(g_effect_id) <= 0) {
        return 0;
    }
    effect_scene_init();
    g_overlay_header[3] = effect_run_camera_tasks;
    g_overlay_header[4] = effect_run_update_tasks;
    return 0;
}

int effect_run_camera_tasks(void)
{
    g_screen_offset_y = 0.0f;
    g_screen_offset_x = 0.0f;
    effect_task_run_group(1);
    MsScreenOffset(g_screen_offset_x, g_screen_offset_y);
    return 0;
}

int effect_run_update_tasks(void)
{
    effect_task_run_group(0);
    effect_task_run_group(2);
    return 0;
}

int effect_empty_callback_stub(int a)
{
    return 0;
}

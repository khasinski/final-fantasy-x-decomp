#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B00000[];
extern float D_01B0078C;
extern float D_01B00790;
extern int D_01B05B54;

void MsScreenOffset(float a, float b);

int effect_run_camera_tasks(void);
int effect_run_update_tasks(void);
int func_01B009B0(int a);
void func_01B009D8(void);
void effect_targets_init_battle(void);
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

    D_01B05B50 = eff_id;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    res = D_01B0B670;
    op_oef2_set2(res);
    effect_tex_clut_cue_range(res, 0, 1000);
    effect_sound_cue_range(res, 0, 1000);
    D_01B05B54 = 0;
    return 0;
}

int effect_teardown_screen_state(int a)
{
    effect_restore_screen_color();
    effect_set_map_color_mod(0);
    effect_clear_blur_and_offset();
    return func_01B009B0(a);
}

int effect_wait_ready_and_start_cast_motion(void)
{
    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    if (D_01B05B54 == 0) {
        int one = 1;

        MsEffectReady(D_01B05B50, 1);
        D_01B05B54 = one;
    }
    if (MsEffectMotionLevel(D_01B05B50) <= 0) {
        return 0;
    }
    func_01B009D8();
    D_01B00000[3] = effect_run_camera_tasks;
    D_01B00000[4] = effect_run_update_tasks;
    return 0;
}

int effect_run_camera_tasks(void)
{
    D_01B00790 = 0.0f;
    D_01B0078C = 0.0f;
    effect_task_run_group(1);
    MsScreenOffset(D_01B0078C, D_01B00790);
    return 0;
}

int effect_run_update_tasks(void)
{
    effect_task_run_group(0);
    effect_task_run_group(2);
    return 0;
}

int func_01B009B0(int a)
{
    return 0;
}

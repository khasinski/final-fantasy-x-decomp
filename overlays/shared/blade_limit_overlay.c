/* EE Battle-Effect Overlay: group 0x11, file 09439 (0x01B01450..0x01B015E8)
 * Shared across 5 open containers: 9438, 9439, 9440, 9441, 9494
 * .text: 3 functions (404 bytes)
 */
#include "shared/script/effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"
#include "blade_effect_runtime.h"

extern int g_limit_draw_hook_id;
extern int g_limit_stage;

void effect_limit_overlay_draw(void *, void *);
int effect_target_get_chr_id(int idx);
int MsEffectLimitStart(int, int);
int MsEffectLimitSync(int id);
void Sg_SetPause(signed char v);
int MsGetDamageLimit(int, int);

void effect_limit_overlay_init(void)
{
    g_limit_fade_timer = 10;
    g_limit_stage = 0;
    g_framebuffer_captured = 0;
    g_limit_draw_hook_id = op_func_after_ot3d_set(effect_limit_overlay_draw, 0, 0, 0);
}

void effect_limit_overlay_step(EffectScript *vm)
{
    int ch = effect_target_get_chr_id(-1);

    switch (g_limit_stage) {
    case 0:
        if (--g_limit_fade_timer <= 0) {
            MsEffectLimitStart(ch, 0);
            g_limit_stage = 1;
        }
        break;
    case 1:
        if (MsEffectLimitSync(ch) >= 0) {
            g_limit_fade_timer = 0;
            g_limit_stage = 2;
        }
        break;
    case 2:
        if (++g_limit_fade_timer >= 10) {
            g_limit_stage = 3;
            vm->state = EFFECT_SCRIPT_RUNNING;
        }
        break;
    }
}

void effect_limit_overlay_free(void)
{
    Sg_SetPause(0);
    op_func_after_ot3d_free(g_limit_draw_hook_id);
    g_limit_draw_hook_id = -1;
    g_limit_mode = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
}

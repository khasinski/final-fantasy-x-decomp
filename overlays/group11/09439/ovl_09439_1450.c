/* EE Battle-Effect Overlay: group 0x11, file 09439 (0x01B01450..0x01B015E8)
 * Shared across 5 open containers: 9438, 9439, 9440, 9441, 9494
 * .text: 3 functions (404 bytes)
 */
#include "effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"
#include "externs.h"

extern int D_01B081A8;
extern int D_01B081B0;

void func_01B00FF8(void *arg0, void *arg1);
int effect_target_get_chr_id(int a0);
void MsEffectLimitStart(int a0, int a1);
int MsEffectLimitSync(int a0);
void Sg_SetPause(signed char a0);
int MsGetDamageLimit(int a0, int a1);

void effect_limit_overlay_init(void)
{
    D_01B081AC = 10;
    D_01B081B0 = 0;
    D_01B081B8 = 0;
    D_01B081A8 = op_func_after_ot3d_set(func_01B00FF8, 0, 0, 0);
}

void effect_limit_overlay_step(EffectScript *a0)
{
    int ch = effect_target_get_chr_id(-1);

    switch (D_01B081B0) {
    case 0:
        if (--D_01B081AC <= 0) {
            MsEffectLimitStart(ch, 0);
            D_01B081B0 = 1;
        }
        break;
    case 1:
        if (MsEffectLimitSync(ch) >= 0) {
            D_01B081AC = 0;
            D_01B081B0 = 2;
        }
        break;
    case 2:
        if (++D_01B081AC >= 10) {
            D_01B081B0 = 3;
            a0->state = EFFECT_SCRIPT_RUNNING;
        }
        break;
    }
}

void effect_limit_overlay_free(void)
{
    Sg_SetPause(0);
    op_func_after_ot3d_free(D_01B081A8);
    D_01B081A8 = -1;
    D_01B081B4 = MsGetDamageLimit(D_01B080D0, effect_target_get_chr_id(0));
}

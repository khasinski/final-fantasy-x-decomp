#include "paired_scene.h"

extern u8 g_sym_d9d8[];
extern u32 g_sym_da1c;
extern Scene9654 *g_state_db20;
extern int g_sym_d9d0;

extern u32 g_fn_8fa0(void *, u32);
extern void MsEffectTerminate(int);
void func_01B040F8(void)
{
    Scene9654 *st = g_state_db20;
    u32 r = g_fn_8fa0(g_sym_d9d8, g_sym_da1c);

    if (r == 1 && st->finished == r) {
        MsEffectTerminate(g_sym_d9d0);
    }
}

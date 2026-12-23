#include "common.h"

void op_et_tex_load_triger(int a0);
int MsPauseChrEffectAll(int a0);
void func_0029A878(void);

void bahamut_summon_pause_chr_effects(void)
{
    op_et_tex_load_triger(0);
    MsPauseChrEffectAll(0);
    func_0029A878();
}

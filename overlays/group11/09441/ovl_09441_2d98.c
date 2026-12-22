#include "scene.h"

extern int D_01B093BC;

u8 *MsGetBattleList(int a0, int *a1);
int effect_target_get_chr_id(int a0);
void MsEffectChrMotionOut(int a0);
void MsEffectChrMotionIn(int a0);

void func_01B02D98(void)
{
    particle_mgr_free(&D_01B092E0, &D_01B093A8->objects[3]);
}

int func_01B02DB0(void)
{
    return D_01B093BC == 0;
}

void func_01B02DC0(void)
{
    int count;
    u8 *list;
    u8 id;
    int i;

    list = MsGetBattleList(9, &count);
    id = effect_target_get_chr_id(-1);
    for (i = 0; i < count; i++) {
        u8 c = list[i];
        if (c != id) {
            MsEffectChrMotionOut(c);
        }
    }
}

void func_01B02E40(void)
{
    int count;
    u8 *list;
    u8 id;
    int i;

    list = MsGetBattleList(9, &count);
    id = effect_target_get_chr_id(-1);
    for (i = 0; i < count; i++) {
        u8 c = list[i];
        if (c != id) {
            MsEffectChrMotionIn(c);
        }
    }
}

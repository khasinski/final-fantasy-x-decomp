#include "scene.h"

extern int g_limit_mode;

u8 *MsGetBattleList(int mode, int *out);
int effect_target_get_chr_id(int idx);
void MsEffectChrMotionOut(int id);
void MsEffectChrMotionIn(int id);

void tornado_burst_free(void)
{
    particle_mgr_free(&g_particle_mgr, &g_scene->objects[3]);
}

int tornado_is_overdrive_miss(void)
{
    return g_limit_mode == 0;
}

void effect_allies_motion_out(void)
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

void effect_allies_motion_in(void)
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

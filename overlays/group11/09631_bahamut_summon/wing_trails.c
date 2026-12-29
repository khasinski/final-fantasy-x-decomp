#include "shared/script/effect_script.h"
#include "scene_work.h"

extern int g_wing_trail_bone_ids[];

void bahamut_summon_back_color_lerp_start(void *color, int frames);
void sceVu0UnitMatrix(void *dst);
void effect_target_get_bone_pos(int idx, int bone, void *offset, void *out);
void model_trail_draw(void *trail, void *basis, void *curPos);

void bahamut_summon_set_back_color_from_script(EffectScript *script)
{
    int color[4];

    color[0] = script->reg[0].number;
    color[1] = script->reg[1].number;
    color[2] = script->reg[2].number;
    color[3] = 0x80;
    bahamut_summon_back_color_lerp_start(color, script->reg[3].number);
}

typedef DarkBahamutWork BahamutScene;
#include "group11/09212_bahamut_summon/bahamut_wing_trails.inc.c"

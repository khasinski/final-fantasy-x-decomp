#include "shared/script/effect_script.h"
#include "shared/particle/trail/model_trail.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"
#include "bahamut_scene_globals.h"

extern int g_wing_trail_bone_ids[];

void model_trail_draw(void *trail, void *basis, void *curPos);

void bahamut_summon_set_back_color_from_script(EffectScript *script)
{
    int c[4];

    c[0] = script->reg[0].number;
    c[1] = script->reg[1].number;
    c[2] = script->reg[2].number;
    c[3] = 0x80;
    bahamut_summon_back_color_lerp_start(c, script->reg[3].number);
}

void bahamut_summon_wing_trails_task(void)
{
    float m[4][4];
    float pos[4];
    FadeScene *scene = (FadeScene *)g_scene_work;
    ModelTrail *trail;
    int i;

    sceVu0UnitMatrix(m);
    trail = scene->set.trails;
    m[0][0] = m[1][1] = m[2][2] = 0.3f;
    for (i = 0; i < 4; i++) {
        effect_target_get_bone_pos(-1, g_wing_trail_bone_ids[i], 0, pos);
        if (scene->set.enabled == 0) {
            if (trail->startColor.rgba[3] >= 2) {
                trail->startColor.rgba[3]--;
            } else {
                trail->startColor.rgba[3] = 0;
            }
        }
        model_trail_draw(trail, m, pos);
        trail++;
    }
}

#include "effect_script.h"
#include "scene.h"

extern int g_wing_trail_bone_ids[];

void bahamut_summon_back_color_lerp_start(void *color, int frames);
void sceVu0UnitMatrix(void *dst);
void effect_target_get_bone_pos(int idx, int bone, int offset, void *out);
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

void bahamut_summon_wing_trails_task(P8Task *task)
{
    float basis[4][4];
    float pos[4];
    DarkBahamutWork *scene = g_scene_work;
    ModelTrail *trail;
    int i;

    sceVu0UnitMatrix(basis);
    trail = scene->set.trails;
    basis[0][0] = basis[1][1] = basis[2][2] = 0.3f;
    for (i = 0; i < 4; i++) {
        effect_target_get_bone_pos(-1, g_wing_trail_bone_ids[i], 0, pos);
        if (scene->set.enabled == 0) {
            if (trail->startColor.rgba[3] >= 2) {
                trail->startColor.rgba[3]--;
            } else {
                trail->startColor.rgba[3] = 0;
            }
        }
        model_trail_draw(trail, basis, pos);
        trail++;
    }
}

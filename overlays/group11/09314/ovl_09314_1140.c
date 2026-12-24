#include "effect_script.h"
#include "common.h"

#include "ovl_vec.h"
extern s32 g_target_count;
extern EffectScriptWord g_scene_script_code_one_target[];
extern EffectScriptWord g_scene_script_code_two_targets_wide[];
extern EffectScriptWord g_scene_script_code_two_targets_narrow[];
extern EffectScriptWord g_scene_script_code_three_targets[];
extern EffectScript g_scene_script;

extern void effect_target_get_pos(s32, void *, s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_script_start(EffectScript *, EffectScriptWord *);

void mana_beam_select_script(void)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    EffectScriptWord *arg;
    s32 ang;

    effect_target_get_pos(-1, &v00, 3);
    switch (g_target_count) {
    case 1:
        arg = g_scene_script_code_one_target;
        break;
    case 2:
        effect_target_get_pos(0, &v10, 3);
        vec3_dir_to_pitch_yaw(&v20, &v00, &v10);
        effect_target_get_pos(1, &v10, 3);
        vec3_dir_to_pitch_yaw(&v30, &v00, &v10);
        ang = (s32)((v30.y * 180.0f) / 3.1415927f - (v20.y * 180.0f) / 3.1415927f);
        ang = (ang >= 0) ? ang : -ang;
        if (ang > 180) {
            ang = 360 - ang;
        }
        if (ang > 25) {
            arg = g_scene_script_code_two_targets_wide;
        } else {
            arg = g_scene_script_code_two_targets_narrow;
        }
        break;
    case 3:
        arg = g_scene_script_code_three_targets;
        break;
    default:
        return;
    }
    effect_script_start(&g_scene_script, arg);
}

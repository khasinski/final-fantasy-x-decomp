#include "effect_script.h"
#include "common.h"

#include "ovl_vec.h"
extern s32 D_01B008D4;
extern EffectScriptWord D_01B006A8[];
extern EffectScriptWord D_01B006D8[];
extern EffectScriptWord D_01B00758[];
extern EffectScriptWord D_01B007D8[];
extern EffectScript D_01B08408;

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
    switch (D_01B008D4) {
    case 1:
        arg = D_01B006A8;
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
            arg = D_01B006D8;
        } else {
            arg = D_01B00758;
        }
        break;
    case 3:
        arg = D_01B007D8;
        break;
    default:
        return;
    }
    effect_script_start(&D_01B08408, arg);
}
